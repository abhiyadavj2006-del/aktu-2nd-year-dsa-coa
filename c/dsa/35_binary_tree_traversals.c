/*
 * 35_binary_tree_traversals.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: A binary tree built with LINKED NODES (struct + pointers), and
 *       the three classic traversals: inorder, preorder, postorder.
 *       This builds on file 34 - same tree, but now with pointers
 *       instead of an array.
 * WHY IT MATTERS: Tree traversals are the most asked Unit 4 exam topic.
 *       Once you can walk a tree in all three orders, you can do almost
 *       any tree question (search, height, expression trees).
 * HOW IT WORKS: Each node holds data + a left pointer + a right
 *       pointer. A traversal is a small recursive function: the only
 *       difference between the three is WHEN the node itself is printed
 *       - before (pre), between (in) or after (post) its children.
 *
 * Time complexity: Each traversal visits every node once: O(n).
 * Space complexity: O(h) recursion stack, h = height of the tree.
 */
#include <stdio.h>
#include <stdlib.h>

/* One node of the tree. */
struct Node {
    char data;
    struct Node *left;
    struct Node *right;
};

/* Create a single new node with no children yet. */
struct Node *newNode(char data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Inorder: left subtree, then the node, then the right subtree.
 * For a BST this prints the values in sorted order. */
void inorder(struct Node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%c ", root->data);
    inorder(root->right);
}

/* Preorder: the node first, then left, then right.
 * Useful for copying a tree or printing its structure. */
void preorder(struct Node *root) {
    if (root == NULL)
        return;
    printf("%c ", root->data);
    preorder(root->left);
    preorder(root->right);
}

/* Postorder: left, then right, then the node.
 * Useful for deleting a tree or evaluating an expression tree. */
void postorder(struct Node *root) {
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%c ", root->data);
}

/* Count the nodes (recursion: 1 + nodes on the left + nodes on the right). */
int countNodes(struct Node *root) {
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/* Height: longest path from this node down to a leaf (leaf = 1). */
int height(struct Node *root) {
    if (root == NULL)
        return 0;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int main(void) {
    /* Build this tree by hand:
     *          A
     *        /   \
     *       B     C
     *      / \   /
     *     D   E F
     */
    struct Node *root = newNode('A');
    root->left = newNode('B');
    root->right = newNode('C');
    root->left->left = newNode('D');
    root->left->right = newNode('E');
    root->right->left = newNode('F');

    printf("=== Binary Tree Traversals (Linked Representation) ===\n");
    printf("Tree:\n");
    printf("          A\n        /   \\\n       B     C\n      / \\   /\n     D   E F\n\n");

    printf("Inorder   (left, root, right): ");
    inorder(root);
    printf("\nPreorder  (root, left, right): ");
    preorder(root);
    printf("\nPostorder (left, right, root): ");
    postorder(root);
    printf("\n\nTotal nodes: %d\n", countNodes(root));
    printf("Height of tree: %d\n", height(root));
    return 0;
}
