/*
 * 05 - Doubly Linked List
 * ------------------------
 * What is this?  Like a singly linked list (see file 04), but every
 * node also has a `prev` pointer to the node BEFORE it. So you can
 * walk the list forwards AND backwards.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Linked Lists).
 * The extra pointer costs a little memory but makes deletion and
 * backward traversal easy -- a common exam comparison question.
 * How it works: each insert/delete must fix TWO links (next and
 * prev). The first node's prev is NULL and the last node's next
 * is NULL, marking the two ends.
 *
 * Time complexity: insert/delete at a known node O(1),
 * search/traverse O(n).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>
#include <stdlib.h>

/* One node: a link backwards, the data, and a link forwards. */
typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

Node *new_node(int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    p->data = value;
    p->prev = NULL;
    p->next = NULL;
    return p;
}

/* Insert at the beginning. */
Node *insert_begin(Node *head, int value) {
    Node *p = new_node(value);
    p->next = head;
    if (head != NULL) {
        head->prev = p;   /* old head now points back to the new node */
    }
    return p;
}

/* Insert at the end: walk to the last node and link the new node after it. */
Node *insert_end(Node *head, int value) {
    Node *p = new_node(value);
    Node *temp;
    if (head == NULL) {
        return p;
    }
    temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = p;
    p->prev = temp;
    return head;
}

/* Delete the first node whose data equals `value`. */
Node *delete_value(Node *head, int value) {
    Node *temp = head;
    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Delete: %d not found.\n", value);
        return head;
    }
    if (temp->prev != NULL) {
        temp->prev->next = temp->next;   /* link the left neighbour forward */
    } else {
        head = temp->next;               /* deleting the head */
    }
    if (temp->next != NULL) {
        temp->next->prev = temp->prev;   /* link the right neighbour back */
    }
    free(temp);
    return head;
}

/* Print from first node to last node. */
void display_forward(Node *head) {
    Node *temp = head;
    printf("Forward:  ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* Print from last node back to the first node. */
void display_backward(Node *head) {
    Node *temp = head;
    if (temp == NULL) {
        printf("Backward: NULL\n");
        return;
    }
    /* First walk to the last node... */
    while (temp->next != NULL) {
        temp = temp->next;
    }
    /* ...then walk backwards using prev pointers. */
    printf("Backward: ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    }
    printf("NULL\n");
}

void free_list(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    Node *head = NULL;

    printf("=== 05 - Doubly Linked List (Unit 1) ===\n\n");

    printf("1) Insert 10, 20, 30 at the end:\n");
    head = insert_end(head, 10);
    head = insert_end(head, 20);
    head = insert_end(head, 30);
    display_forward(head);
    display_backward(head);

    printf("\n2) Insert 5 at the beginning:\n");
    head = insert_begin(head, 5);
    display_forward(head);
    display_backward(head);

    printf("\n3) Delete 20 (a middle node -- no search from head needed\n"
           "   to fix the links once the node is found):\n");
    head = delete_value(head, 20);
    display_forward(head);
    display_backward(head);

    printf("\nKey idea: the prev pointer lets you go backwards and delete\n"
           "a node without finding its predecessor first -- but every\n"
           "insert/delete must update two links instead of one.\n");
    free_list(head);
    return 0;
}
