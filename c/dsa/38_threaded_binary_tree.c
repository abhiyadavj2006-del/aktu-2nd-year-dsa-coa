/*
 * 38_threaded_binary_tree.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: An INORDER-THREADED binary tree. In a normal tree, about half
 *       the pointers are NULL (leaf nodes have no children). Threading
 *       reuses those NULL pointers as "threads" that point to the node's
 *       inorder predecessor / successor - so inorder traversal needs
 *       NO recursion and NO stack.
 * WHY IT MATTERS: A favourite "advanced tree" question in Unit 4. It
 *       shows a clever use of wasted space and is asked because it is
 *       different from the ordinary recursive traversals.
 * HOW IT WORKS: Each node has two flags: leftThread (is the left
 *       pointer a thread or a real child?) and rightThread. To walk
 *       inorder: start at the leftmost node, print it, then follow its
 *       right thread (or go to the leftmost node of its right child).
 *
 * Time complexity: Inorder traversal O(n), no extra stack space.
 */
#include <stdio.h>
#include <stdlib.h>

/* One node. A "thread" flag = 1 means the pointer is a thread to the
 * inorder neighbour; 0 means it is a real child link. */
struct Node {
    int data;
    struct Node *left, *right;
    int leftThread;    /* 1 = left is a thread, 0 = left is a real child */
    int rightThread;   /* 1 = right is a thread, 0 = right is a real child */
};

struct Node *newNode(int data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    node->leftThread = 1;   /* start as threads (no children yet) */
    node->rightThread = 1;
    return node;
}

/* Insert a value into the threaded BST, keeping the threads correct.
 * New node goes where a NULL/thread pointer was, and it inherits the
 * threads of the pointer it replaces. */
struct Node *insert(struct Node *root, int data) {
    struct Node *current = root;
    struct Node *parent = NULL;

    /* Walk down the BST the usual way (real child links only). */
    while (current != NULL) {
        if (data == current->data) {
            printf("  %d already present\n", data);
            return root;
        }
        parent = current;
        if (data < current->data) {
            if (current->leftThread == 0)
                current = current->left;
            else
                break;
        } else {
            if (current->rightThread == 0)
                current = current->right;
            else
                break;
        }
    }

    struct Node *node = newNode(data);
    if (parent == NULL) {
        /* First node in the tree. */
        return node;
    }
    if (data < parent->data) {
        /* New node becomes parent's left child. Its right thread
         * points to the parent (its inorder successor); its left
         * thread points to whatever parent's left thread pointed to. */
        node->left = parent->left;
        node->right = parent;
        parent->leftThread = 0;
        parent->left = node;
    } else {
        node->left = parent;
        node->right = parent->right;
        parent->rightThread = 0;
        parent->right = node;
    }
    return root;
}

/* Leftmost node of the subtree rooted at 'node' (follow real left links). */
struct Node *leftmost(struct Node *node) {
    if (node == NULL)
        return NULL;
    while (node->leftThread == 0)
        node = node->left;
    return node;
}

/* Inorder traversal WITHOUT recursion or stack:
 * start at the leftmost node, print it, then move to the inorder
 * successor: if the right pointer is a thread, follow it directly;
 * otherwise go to the leftmost node of the right subtree. */
void inorderThreaded(struct Node *root) {
    struct Node *current = leftmost(root);
    while (current != NULL) {
        printf("%d ", current->data);
        if (current->rightThread == 1)
            current = current->right;          /* follow the thread */
        else
            current = leftmost(current->right);
    }
    printf("\n");
}

int main(void) {
    struct Node *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);

    printf("=== Inorder-Threaded Binary Tree ===\n");
    printf("Inserting: 50 30 70 20 40 60 80\n");
    for (int i = 0; i < n; i++)
        root = insert(root, values[i]);

    printf("Inorder traversal (no recursion, no stack): ");
    inorderThreaded(root);
    printf("(A normal BST inorder would print the same sorted order.)\n");
    return 0;
}
