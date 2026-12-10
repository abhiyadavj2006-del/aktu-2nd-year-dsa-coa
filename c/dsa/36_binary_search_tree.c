/*
 * 36_binary_search_tree.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: A Binary Search Tree (BST) - a binary tree with ONE rule: every
 *       value in the left subtree is SMALLER than the node, and every
 *       value in the right subtree is BIGGER. That rule makes searching
 *       as fast as binary search.
 * WHY IT MATTERS: The core tree of Unit 4 - insert, delete, search and
 *       modify are all standard exam questions, and inorder traversal
 *       of a BST gives the values in sorted order.
 * HOW IT WORKS: To search, compare with the root and walk left or right
 *       until you find the value or run out of tree. Insert works the
 *       same way - walk down to an empty spot. Delete has three cases:
 *       leaf (just remove it), one child (replace by the child), two
 *       children (replace by the smallest value in the right subtree).
 *
 * Time complexity: Average O(log n) for insert/search/delete (balanced
 *       tree); worst O(n) if the tree becomes a straight line.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *newNode(int data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Insert a value: walk down left/right by comparing, and attach the
 * new node where an empty (NULL) spot is found. */
struct Node *insert(struct Node *root, int data) {
    if (root == NULL)
        return newNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    /* equal values: ignore (no duplicates in this BST) */
    return root;
}

/* Search: at each node go left if smaller, right if bigger. */
struct Node *search(struct Node *root, int key) {
    if (root == NULL || root->data == key)
        return root;                /* found it, or ran out of tree */
    if (key < root->data)
        return search(root->left, key);
    return search(root->right, key);
}

/* Find the smallest value in a subtree: keep going left. */
struct Node *findMin(struct Node *root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

/* Delete a value. Three cases:
 *  1. Leaf node        -> just free it.
 *  2. One child        -> replace the node by its child.
 *  3. Two children     -> copy the smallest value of the right
 *                         subtree (inorder successor) into this node,
 *                         then delete that successor from the right. */
struct Node *deleteNode(struct Node *root, int key) {
    if (root == NULL)
        return root;
    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        if (root->left == NULL) {           /* one child or leaf */
            struct Node *temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            struct Node *temp = root->left;
            free(root);
            return temp;
        }
        /* Two children: replace with inorder successor. */
        struct Node *successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }
    return root;
}

/* Modify = delete the old value, insert the new one. */
struct Node *modify(struct Node *root, int oldValue, int newValue) {
    if (search(root, oldValue) == NULL) {
        printf("  Cannot modify: %d not found\n", oldValue);
        return root;
    }
    root = deleteNode(root, oldValue);
    root = insert(root, newValue);
    printf("  Modified %d -> %d\n", oldValue, newValue);
    return root;
}

/* Inorder traversal of a BST prints values in sorted order. */
void inorder(struct Node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root) {
    if (root == NULL)
        return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root) {
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

int main(void) {
    struct Node *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);

    printf("=== Binary Search Tree (BST) ===\n");
    printf("Inserting: 50 30 70 20 40 60 80\n");
    for (int i = 0; i < n; i++)
        root = insert(root, values[i]);

    printf("Inorder   (sorted order): ");
    inorder(root);
    printf("\nPreorder:  ");
    preorder(root);
    printf("\nPostorder: ");
    postorder(root);
    printf("\n");

    printf("\nSearching:\n");
    printf("  40 %s\n", search(root, 40) ? "found" : "not found");
    printf("  99 %s\n", search(root, 99) ? "found" : "not found");

    printf("\nDeleting 20 (leaf node):\n");
    root = deleteNode(root, 20);
    printf("  Inorder now: ");
    inorder(root);
    printf("\nDeleting 30 (one child: 40):\n");
    root = deleteNode(root, 30);
    printf("  Inorder now: ");
    inorder(root);
    printf("\nDeleting 50 (root, two children):\n");
    root = deleteNode(root, 50);
    printf("  Inorder now: ");
    inorder(root);
    printf("\n\nModifying 70 -> 75:\n");
    root = modify(root, 70, 75);
    printf("  Inorder now: ");
    inorder(root);
    printf("\n");
    return 0;
}
