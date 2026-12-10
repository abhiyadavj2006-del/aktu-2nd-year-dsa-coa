/*
 * 04 - Singly Linked List (Pointer Implementation)
 * -------------------------------------------------
 * What is this?  A list where each element ("node") holds some data
 * and a pointer to the NEXT node. Unlike an array, nodes need not sit
 * side by side in memory, and the list can grow or shrink easily.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Linked Lists).
 * This is the most important Unit 1 topic -- it returns in stacks,
 * queues and trees, and is asked in almost every exam.
 * How it works: we keep a `head` pointer to the first node. Insert
 * and delete only re-point a few links; nothing is shifted. The last
 * node's `next` is NULL, which means "end of list".
 *
 * Time complexity: insert/delete at head O(1), at end or position O(n),
 * search/traverse O(n). No shifting, unlike an array.
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>
#include <stdlib.h>

/* One node: data + a pointer to the next node. */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* Make a new node holding `value`, with next = NULL. */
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

/* Insert at the beginning: new node points to the old head. */
Node *insert_begin(Node *head, int value) {
    Node *p = new_node(value);
    p->next = head;
    return p;              /* new node is now the head */
}

/* Insert at the end: walk to the last node, then link the new node. */
Node *insert_end(Node *head, int value) {
    Node *p = new_node(value);
    Node *temp;
    if (head == NULL) {
        return p;          /* empty list: new node becomes the head */
    }
    temp = head;
    while (temp->next != NULL) {
        temp = temp->next; /* keep walking until the last node */
    }
    temp->next = p;
    return head;
}

/* Insert at position `pos` (0 = beginning). */
Node *insert_pos(Node *head, int pos, int value) {
    Node *p, *temp;
    int i;
    if (pos == 0) {
        return insert_begin(head, value);
    }
    temp = head;
    /* Walk to the node just BEFORE the place we want to insert. */
    for (i = 0; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Insert failed: position %d is beyond the list.\n", pos);
        return head;
    }
    p = new_node(value);
    p->next = temp->next;  /* new node points to what came after */
    temp->next = p;        /* previous node now points to the new node */
    return head;
}

/* Delete the first node whose data equals `value`. */
Node *delete_value(Node *head, int value) {
    Node *temp = head, *prev = NULL;
    while (temp != NULL && temp->data != value) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Delete: %d not found.\n", value);
        return head;
    }
    if (prev == NULL) {
        head = temp->next;         /* deleting the head node */
    } else {
        prev->next = temp->next;   /* skip over the deleted node */
    }
    free(temp);                    /* give the memory back */
    return head;
}

/* Search: return 1 if found, 0 otherwise. */
int search(Node *head, int key) {
    Node *temp = head;
    while (temp != NULL) {
        if (temp->data == key) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

/* Print the list from head to end. */
void display(Node *head) {
    Node *temp = head;
    printf("List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* Reverse the list by flipping every link, one node at a time. */
Node *reverse(Node *head) {
    Node *prev = NULL, *curr = head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;   /* remember the next node before we break the link */
        curr->next = prev;   /* flip this node's link backwards */
        prev = curr;         /* move prev and curr one step forward */
        curr = next;
    }
    return prev;             /* prev is the new head */
}

/* Free every node so no memory is leaked. */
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

    printf("=== 04 - Singly Linked List (Unit 1) ===\n\n");

    printf("1) Insert 10, 20, 30 at the end:\n");
    head = insert_end(head, 10);
    head = insert_end(head, 20);
    head = insert_end(head, 30);
    display(head);

    printf("\n2) Insert 5 at the beginning:\n");
    head = insert_begin(head, 5);
    display(head);

    printf("\n3) Insert 15 at position 2:\n");
    head = insert_pos(head, 2, 15);
    display(head);

    printf("\n4) Search for 20: %s\n", search(head, 20) ? "found" : "not found");
    printf("   Search for 99: %s\n", search(head, 99) ? "found" : "not found");

    printf("\n5) Delete 20:\n");
    head = delete_value(head, 20);
    display(head);

    printf("\n6) Reverse the list:\n");
    head = reverse(head);
    display(head);

    printf("\nKey idea: insert/delete only change pointers -- nothing\n"
           "is shifted, which is why linked lists beat arrays here.\n");
    free_list(head);
    return 0;
}
