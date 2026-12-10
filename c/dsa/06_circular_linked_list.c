/*
 * 06 - Circular Linked List
 * --------------------------
 * What is this?  A singly linked list (see file 04) whose last node
 * points BACK to the first node instead of NULL, so the list forms
 * a circle with no end.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Linked Lists).
 * It is used for round-robin scheduling and for lists you need to
 * keep cycling through, and it appears in exam comparisons.
 * How it works: we keep a `tail` pointer (last node). tail->next is
 * always the head, so head = tail->next. Insert/delete must keep
 * that circle unbroken. Traversal stops when we come back to head.
 *
 * Time complexity: insert at head/end O(1) using the tail pointer,
 * search/traverse O(n).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>
#include <stdlib.h>

/* One node: data + pointer to the next node (same as file 04). */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *new_node(int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    p->data = value;
    p->next = NULL;
    return p;
}

/* Insert at the beginning. `tail` is returned (it may be unchanged). */
Node *insert_begin(Node *tail, int value) {
    Node *p = new_node(value);
    if (tail == NULL) {
        p->next = p;       /* only node: it points to itself */
        return p;
    }
    p->next = tail->next;  /* new node points to the old head */
    tail->next = p;        /* tail now points to the new head */
    return tail;
}

/* Insert at the end: the new node becomes the new tail. */
Node *insert_end(Node *tail, int value) {
    Node *p = new_node(value);
    if (tail == NULL) {
        p->next = p;
        return p;
    }
    p->next = tail->next;  /* new node points to the head */
    tail->next = p;        /* old tail points to the new node */
    return p;              /* new node is the new tail */
}

/* Delete the first node whose data equals `value`. */
Node *delete_value(Node *tail, int value) {
    Node *curr, *prev;
    if (tail == NULL) {
        printf("Delete: list is empty.\n");
        return NULL;
    }
    curr = tail->next;     /* start at the head */
    prev = tail;
    /* Walk once around the circle, looking for the value. */
    do {
        if (curr->data == value) {
            break;
        }
        prev = curr;
        curr = curr->next;
    } while (curr != tail->next);

    if (curr->data != value) {
        printf("Delete: %d not found.\n", value);
        return tail;
    }
    if (curr == tail && curr == tail->next) {
        /* Only one node in the whole list. */
        free(curr);
        return NULL;
    }
    prev->next = curr->next;   /* skip over the deleted node */
    if (curr == tail) {
        tail = prev;           /* we deleted the tail: move it back */
    }
    free(curr);
    return tail;
}

/* Print the list once around the circle, starting at the head. */
void display(Node *tail) {
    Node *temp;
    if (tail == NULL) {
        printf("List: (empty)\n");
        return;
    }
    temp = tail->next;         /* head */
    printf("List: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != tail->next);   /* stop when we are back at the head */
    printf("(back to head)\n");
}

void free_list(Node *tail) {
    Node *curr, *next;
    if (tail == NULL) {
        return;
    }
    curr = tail->next;
    tail->next = NULL;         /* break the circle so the loop can end */
    while (curr != NULL) {
        next = curr->next;
        free(curr);
        curr = next;
    }
}

int main(void) {
    Node *tail = NULL;

    printf("=== 06 - Circular Linked List (Unit 1) ===\n\n");

    printf("1) Insert 10, 20, 30 at the end:\n");
    tail = insert_end(tail, 10);
    tail = insert_end(tail, 20);
    tail = insert_end(tail, 30);
    display(tail);

    printf("\n2) Insert 5 at the beginning:\n");
    tail = insert_begin(tail, 5);
    display(tail);

    printf("\n3) Delete 20:\n");
    tail = delete_value(tail, 20);
    display(tail);

    printf("\n4) The circle: after the last node (30) we come back to\n"
           "   the head (5). There is no NULL end -- traversal must\n"
           "   stop when it returns to the head, or it loops forever!\n");

    free_list(tail);
    return 0;
}
