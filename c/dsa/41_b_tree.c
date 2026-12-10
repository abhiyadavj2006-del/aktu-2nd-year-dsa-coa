/*
 * 41_b_tree.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: A B-tree - a tree where each node can hold MANY keys (not just
 *       one) and can have many children. It stays balanced and shallow,
 *       which is why real databases and file systems store their indexes
 *       as B-trees.
 * WHY IT MATTERS: The last tree of Unit 4 and a classic exam topic:
 *       "insert into a B-tree of order m". It is the step from
 *       classroom trees to real-world storage.
 * HOW IT WORKS: Every node holds up to 2t-1 keys (t = minimum degree,
 *       here t = 2, so at most 3 keys per node). A node that gets full
 *       SPLITS into two nodes and pushes its middle key up to the
 *       parent. Splitting keeps the tree balanced at all times.
 *
 * Time complexity: Search/insert/delete O(log n), tree height is small.
 */
#include <stdio.h>
#include <stdlib.h>

#define T 2                  /* minimum degree: a node holds at most 2T-1 = 3 keys */
#define MAX_KEYS (2 * T - 1)
#define MAX_CHILDREN (2 * T)

/* One B-tree node. 'n' = how many keys it currently holds.
 * 'leaf' = 1 if it has no children. */
struct BTreeNode {
    int keys[MAX_KEYS];
    struct BTreeNode *child[MAX_CHILDREN];
    int n;
    int leaf;
};

struct BTreeNode *newNode(int leaf) {
    struct BTreeNode *node = (struct BTreeNode *)malloc(sizeof(struct BTreeNode));
    node->n = 0;
    node->leaf = leaf;
    for (int i = 0; i < MAX_CHILDREN; i++)
        node->child[i] = NULL;
    return node;
}

/* Split the FULL child 'child' of 'parent' (at position i) into two
 * nodes. The middle key moves up into the parent. */
void splitChild(struct BTreeNode *parent, int i, struct BTreeNode *child) {
    struct BTreeNode *newRight = newNode(child->leaf);
    newRight->n = T - 1;                 /* right half keeps T-1 keys */

    /* Copy the upper half of child's keys into the new node. */
    for (int j = 0; j < T - 1; j++)
        newRight->keys[j] = child->keys[j + T];
    /* If it is not a leaf, move the upper half of its children too. */
    if (!child->leaf) {
        for (int j = 0; j < T; j++)
            newRight->child[j] = child->child[j + T];
    }
    child->n = T - 1;                    /* left half keeps T-1 keys */

    /* Make room in the parent for the new child pointer. */
    for (int j = parent->n; j >= i + 1; j--)
        parent->child[j + 1] = parent->child[j];
    parent->child[i + 1] = newRight;

    /* Move the middle key up into the parent. */
    for (int j = parent->n - 1; j >= i; j--)
        parent->keys[j + 1] = parent->keys[j];
    parent->keys[i] = child->keys[T - 1];
    parent->n++;
}

/* Insert a key into a node that is guaranteed NOT to be full. */
void insertNonFull(struct BTreeNode *node, int key) {
    int i = node->n - 1;
    if (node->leaf) {
        /* Leaf: shift bigger keys right and drop the new key in place. */
        while (i >= 0 && node->keys[i] > key) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->n++;
    } else {
        /* Internal node: find which child the key belongs to. */
        while (i >= 0 && node->keys[i] > key)
            i--;
        i++;
        /* If that child is full, split it before going down. */
        if (node->child[i]->n == MAX_KEYS) {
            splitChild(node, i, node->child[i]);
            if (key > node->keys[i])
                i++;
        }
        insertNonFull(node->child[i], key);
    }
}

/* Insert a key into the tree. If the root is full, grow the tree
 * one level: make a new root and split the old one under it. */
struct BTreeNode *insert(struct BTreeNode *root, int key) {
    if (root == NULL) {
        root = newNode(1);
        root->keys[0] = key;
        root->n = 1;
        return root;
    }
    if (root->n == MAX_KEYS) {
        struct BTreeNode *newRoot = newNode(0);
        newRoot->child[0] = root;
        splitChild(newRoot, 0, root);
        insertNonFull(newRoot, key);
        return newRoot;
    }
    insertNonFull(root, key);
    return root;
}

/* Search for a key: at each node, walk right while keys are smaller,
 * then either find it, or go down to the child in between. */
struct BTreeNode *search(struct BTreeNode *root, int key) {
    int i = 0;
    while (i < root->n && key > root->keys[i])
        i++;
    if (i < root->n && key == root->keys[i])
        return root;                     /* found it in this node */
    if (root->leaf)
        return NULL;                     /* leaf reached: not present */
    return search(root->child[i], key);
}

/* Print the tree level by level (each node on one line). */
void display(struct BTreeNode *root, int level) {
    if (root == NULL)
        return;
    printf("  Level %d: [", level);
    for (int i = 0; i < root->n; i++) {
        printf("%d", root->keys[i]);
        if (i < root->n - 1)
            printf(", ");
    }
    printf("] %s\n", root->leaf ? "(leaf)" : "");
    for (int i = 0; i <= root->n; i++)
        display(root->child[i], level + 1);
}

int main(void) {
    struct BTreeNode *root = NULL;
    int values[] = {10, 20, 5, 6, 12, 30, 7, 17};
    int n = sizeof(values) / sizeof(values[0]);

    printf("=== B-Tree (minimum degree t = 2, max 3 keys per node) ===\n");
    printf("Inserting: 10 20 5 6 12 30 7 17\n");
    for (int i = 0; i < n; i++)
        root = insert(root, values[i]);

    printf("\nTree structure (level by level):\n");
    display(root, 0);

    printf("\nSearching:\n");
    printf("  6  %s\n", search(root, 6) ? "found" : "not found");
    printf("  15 %s\n", search(root, 15) ? "found" : "not found");
    printf("\nNote: no node ever holds more than 3 keys - full nodes split\n");
    printf("and push their middle key up, so the tree stays balanced.\n");
    return 0;
}
