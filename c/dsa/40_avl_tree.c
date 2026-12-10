/*
 * 40_avl_tree.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: An AVL tree - a BST that keeps itself BALANCED. After every
 *       insert it checks the balance factor (left height - right
 *       height) of each node; if any node is off by more than 1, it
 *       fixes the tree with a ROTATION.
 * WHY IT MATTERS: The answer to the BST's worst case (file 36 can
 *       degrade to O(n) if values come in sorted order). AVL guarantees
 *       O(log n) always, and its four rotations (LL, RR, LR, RL) are a
 *       standard exam question.
 * HOW IT WORKS: After inserting, walk back up. If a node is left-heavy
 *       by 2: LL case -> right rotation; LR case -> left rotation on
 *       the child, then right rotation. Mirror image for right-heavy
 *       (RR, RL). Each node stores its height so the check is cheap.
 *
 * Time complexity: Insert/search/delete O(log n) guaranteed.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int height;                 /* height of this subtree */
    struct Node *left;
    struct Node *right;
};

struct Node *newNode(int data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = data;
    node->height = 1;           /* a single node has height 1 */
    node->left = NULL;
    node->right = NULL;
    return node;
}

int getHeight(struct Node *node) {
    return (node == NULL) ? 0 : node->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

/* Balance factor = left height - right height.
 * Must stay in {-1, 0, +1} for a balanced tree. */
int getBalance(struct Node *node) {
    if (node == NULL)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}

/* RIGHT rotation (fixes the LL case): the left child becomes the
 * new root of this subtree, the old root drops to its right. */
struct Node *rightRotate(struct Node *y) {
    struct Node *x = y->left;
    struct Node *temp = x->right;
    x->right = y;
    y->left = temp;
    /* Heights must be updated bottom-up: y first, then x. */
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    return x;
}

/* LEFT rotation (fixes the RR case): mirror image of rightRotate. */
struct Node *leftRotate(struct Node *x) {
    struct Node *y = x->right;
    struct Node *temp = y->left;
    y->left = x;
    x->right = temp;
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    return y;
}

/* Insert like a BST, then fix any imbalance on the way back up. */
struct Node *insert(struct Node *root, int data) {
    if (root == NULL)
        return newNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    else
        return root;            /* duplicates not allowed */

    /* Update this node's height, then check its balance. */
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);

    /* LL case: left-heavy, and the new value went to the left-left. */
    if (balance > 1 && data < root->left->data) {
        printf("  LL case at %d -> right rotation\n", root->data);
        return rightRotate(root);
    }
    /* RR case: right-heavy, value went to the right-right. */
    if (balance < -1 && data > root->right->data) {
        printf("  RR case at %d -> left rotation\n", root->data);
        return leftRotate(root);
    }
    /* LR case: left-heavy, but value went left-right. Rotate the
     * child left first, then rotate this node right. */
    if (balance > 1 && data > root->left->data) {
        printf("  LR case at %d -> left rotation on child, then right rotation\n", root->data);
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    /* RL case: right-heavy, value went right-left. Mirror of LR. */
    if (balance < -1 && data < root->right->data) {
        printf("  RL case at %d -> right rotation on child, then left rotation\n", root->data);
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;                /* already balanced */
}

/* Check the whole tree: every node's balance factor must be -1, 0 or 1. */
int isBalanced(struct Node *root) {
    if (root == NULL)
        return 1;
    int b = getBalance(root);
    if (b < -1 || b > 1)
        return 0;
    return isBalanced(root->left) && isBalanced(root->right);
}

void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

int main(void) {
    struct Node *root = NULL;
    /* Values in sorted order on purpose: a plain BST would become a
     * straight line, but the AVL tree rebalances itself every time. */
    int values[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(values) / sizeof(values[0]);

    printf("=== AVL Tree (Self-Balancing BST) ===\n");
    printf("Inserting in sorted order: 10 20 30 40 50 25\n");
    printf("(A plain BST would become a line; AVL rotates to stay balanced.)\n\n");
    for (int i = 0; i < n; i++) {
        printf("Insert %d:\n", values[i]);
        root = insert(root, values[i]);
        printf("  Preorder now: ");
        preorder(root);
        printf("\n");
    }

    printf("\nFinal tree:\n");
    printf("  Inorder (sorted): ");
    inorder(root);
    printf("\n  Preorder: ");
    preorder(root);
    printf("\n  Height: %d\n", getHeight(root));
    printf("  Balanced (every balance factor in -1..1)? %s\n",
           isBalanced(root) ? "YES" : "NO");
    return 0;
}
