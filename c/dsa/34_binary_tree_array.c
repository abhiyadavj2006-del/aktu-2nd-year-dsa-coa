/*
 * 34_binary_tree_array.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: A binary tree stored in a PLAIN ARRAY (no pointers). For a node
 *       at index i, its left child is at 2*i+1 and its right child at
 *       2*i+2; its parent is at (i-1)/2.
 * WHY IT MATTERS: The first tree representation in Unit 4 - the same
 *       layout a heap uses (see file 42). Simple to store and to search
 *       by index, and a favourite short exam question.
 * HOW IT WORKS: The tree is built level by level into the array. Then
 *       we do the three classic traversals (inorder, preorder,
 *       postorder) using the child-index formulas instead of pointers.
 *
 * Time complexity: Traversals O(n). Accessing a child/parent: O(1).
 * Note: array trees waste space if the tree is sparse (many empty slots).
 */
#include <stdio.h>

#define MAX 20

char tree[MAX];             /* the tree, stored as characters */
int size;                   /* how many nodes are stored */

/* Inorder traversal (left, root, right) using child indices. */
void inorder(int index) {
    if (index >= size || tree[index] == ' ')
        return;                     /* empty slot - nothing to print */
    inorder(2 * index + 1);         /* left child */
    printf("%c ", tree[index]);     /* root */
    inorder(2 * index + 2);         /* right child */
}

/* Preorder traversal (root, left, right). */
void preorder(int index) {
    if (index >= size || tree[index] == ' ')
        return;
    printf("%c ", tree[index]);     /* root first */
    preorder(2 * index + 1);
    preorder(2 * index + 2);
}

/* Postorder traversal (left, right, root). */
void postorder(int index) {
    if (index >= size || tree[index] == ' ')
        return;
    postorder(2 * index + 1);
    postorder(2 * index + 2);
    printf("%c ", tree[index]);     /* root last */
}

/* Print the array level by level so the shape of the tree is visible. */
void displayArray(void) {
    printf("  Array storage (index : value):\n");
    for (int i = 0; i < size; i++)
        printf("  [%d] : %c\n", i, tree[i]);
}

int main(void) {
    /* Build this tree level by level:
     *          A
     *        /   \
     *       B     C
     *      / \   /
     *     D   E F
     */
    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F'};
    size = 6;
    for (int i = 0; i < size; i++)
        tree[i] = nodes[i];

    printf("=== Binary Tree using Array Representation ===\n");
    printf("Rule: node at i -> left child 2i+1, right child 2i+2\n\n");
    displayArray();

    printf("\n  Root is '%c' (index 0)\n", tree[0]);
    printf("  Left child of A is '%c' (index 1), right child is '%c' (index 2)\n",
           tree[1], tree[2]);

    printf("\nTraversals:\n");
    printf("  Inorder   (left, root, right): ");
    inorder(0);
    printf("\n  Preorder  (root, left, right): ");
    preorder(0);
    printf("\n  Postorder (left, right, root): ");
    postorder(0);
    printf("\n");
    return 0;
}
