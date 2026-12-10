/*
 * 37_tree_from_traversals.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: Build a binary tree when you are given its INORDER and PREORDER
 *       traversals. (Preorder alone is not enough, inorder alone is not
 *       enough - together they fix the tree uniquely.)
 * WHY IT MATTERS: A classic Unit 4 exam question: "construct the tree
 *       from these two traversals". It tests whether you really
 *       understand what preorder and inorder mean.
 * HOW IT WORKS: The FIRST element of preorder is always the root.
 *       Find that root inside the inorder list: everything to its left
 *       is the left subtree, everything to its right is the right
 *       subtree. Recurse on both sides.
 *
 * Time complexity: O(n^2) in this simple version (linear search for the
 *       root inside inorder each time); O(n) with a hash map.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    char data;
    struct Node *left;
    struct Node *right;
};

struct Node *newNode(char data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Find where 'value' sits in the inorder array (search only the part
 * between inStart and inEnd). */
int searchInorder(char inorder[], int inStart, int inEnd, char value) {
    for (int i = inStart; i <= inEnd; i++)
        if (inorder[i] == value)
            return i;
    return -1;  /* should not happen for valid input */
}

/* Build the tree. preIndex points at the current root inside the
 * preorder array (it moves forward as we consume roots). */
struct Node *buildTree(char inorder[], char preorder[],
                       int inStart, int inEnd, int *preIndex) {
    if (inStart > inEnd)
        return NULL;                /* empty subtree */

    /* Step 1: the next preorder element is the root of this subtree. */
    char rootValue = preorder[*preIndex];
    (*preIndex)++;
    struct Node *root = newNode(rootValue);

    /* Step 2: find the root inside inorder - it splits left and right. */
    int inRoot = searchInorder(inorder, inStart, inEnd, rootValue);

    /* Step 3: build the left subtree, then the right subtree. */
    root->left = buildTree(inorder, preorder, inStart, inRoot - 1, preIndex);
    root->right = buildTree(inorder, preorder, inRoot + 1, inEnd, preIndex);
    return root;
}

/* Print traversals of the rebuilt tree to prove it matches the input. */
void printInorder(struct Node *root) {
    if (root == NULL) return;
    printInorder(root->left);
    printf("%c ", root->data);
    printInorder(root->right);
}

void printPreorder(struct Node *root) {
    if (root == NULL) return;
    printf("%c ", root->data);
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(struct Node *root) {
    if (root == NULL) return;
    printPostorder(root->left);
    printPostorder(root->right);
    printf("%c ", root->data);
}

int main(void) {
    /* Given traversals of this tree:
     *          A
     *        /   \
     *       B     C
     *      / \   /
     *     D   E F
     */
    char inorder[]  = {'D', 'B', 'E', 'A', 'F', 'C'};
    char preorder[] = {'A', 'B', 'D', 'E', 'C', 'F'};
    int n = 6;

    printf("=== Construct Binary Tree from Inorder + Preorder ===\n");
    printf("Given inorder : D B E A F C\n");
    printf("Given preorder: A B D E C F\n\n");

    int preIndex = 0;
    struct Node *root = buildTree(inorder, preorder, 0, n - 1, &preIndex);

    printf("Tree rebuilt. Verifying by traversing it again:\n");
    printf("  Inorder   : ");
    printInorder(root);
    printf("  (should match given inorder)\n");
    printf("  Preorder  : ");
    printPreorder(root);
    printf("  (should match given preorder)\n");
    printf("  Postorder : ");
    printPostorder(root);
    printf("\n");
    return 0;
}
