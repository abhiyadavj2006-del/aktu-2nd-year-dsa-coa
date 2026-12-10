/*
 * 11 - Stack Using a Linked List (Push, Pop, Peek)
 * -------------------------------------------------
 * What is this?  The same STACK idea as file 10 (LIFO: last in,
 * first out), but built on a linked list instead of an array.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Stacks). The
 * exam often asks for both implementations and their comparison.
 * How it works: the TOP of the stack is the HEAD of the list.
 * Push = insert at the head (file 04); pop = delete the head.
 * There is no fixed size, so there is no overflow -- the stack
 * grows as long as memory is available.
 *
 * Time complexity: push, pop, peek are all O(1).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>
#include <stdlib.h>

/* One node: data + pointer to the node below it in the stack. */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* The top of the stack is just the head pointer. NULL = empty. */
int isEmpty(Node *top) {
    return top == NULL;
}

/* Push: make a new node and put it on top (at the head). */
Node *push(Node *top, int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Push %d: memory full!\n", value);
        return top;
    }
    p->data = value;
    p->next = top;   /* new node points to the old top */
    printf("   Push %d.\n", value);
    return p;        /* new node is now the top */
}

/* Pop: remove the top node, return the new top through `top`,
   and hand the popped value back through `popped`. */
Node *pop(Node *top, int *popped) {
    Node *temp;
    if (isEmpty(top)) {
        printf("   Pop: UNDERFLOW -- stack is empty!\n");
        *popped = -1;
        return NULL;
    }
    temp = top;
    *popped = temp->data;
    top = temp->next;   /* the next node becomes the new top */
    free(temp);         /* give the old top node's memory back */
    return top;
}

/* Peek: look at the top value without removing it. */
int peek(Node *top) {
    if (isEmpty(top)) {
        printf("   Peek: stack is empty.\n");
        return -1;
    }
    return top->data;
}

/* Print the stack from top to bottom. */
void display(Node *top) {
    Node *temp = top;
    printf("   Stack (top -> bottom): ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void free_stack(Node *top) {
    Node *temp;
    while (top != NULL) {
        temp = top;
        top = top->next;
        free(temp);
    }
}

int main(void) {
    Node *top = NULL;   /* empty stack */
    int value;

    printf("=== 11 - Stack Using a Linked List (Unit 2) ===\n\n");

    printf("1) Push 10, 20, 30:\n");
    top = push(top, 10);
    top = push(top, 20);
    top = push(top, 30);
    display(top);

    printf("\n2) Peek (look at the top without removing it): %d\n", peek(top));
    display(top);

    printf("\n3) Pop twice:\n");
    top = pop(top, &value);
    printf("   Popped: %d\n", value);
    top = pop(top, &value);
    printf("   Popped: %d\n", value);
    display(top);

    printf("\n4) Push 40, 50, 60, 70 -- no fixed size, so no overflow:\n");
    top = push(top, 40);
    top = push(top, 50);
    top = push(top, 60);
    top = push(top, 70);
    display(top);

    printf("\n5) Pop everything, then one extra pop (underflow):\n");
    while (!isEmpty(top)) {
        top = pop(top, &value);
        printf("   Popped: %d\n", value);
    }
    top = pop(top, &value);

    printf("\nArray stack (file 10) vs linked stack (this file):\n"
           "  * Array: fixed size (overflow possible), but no malloc.\n"
           "  * Linked: grows freely, but each push needs malloc.\n"
           "  * Both: push/pop/peek are O(1).\n");
    free_stack(top);
    return 0;
}
