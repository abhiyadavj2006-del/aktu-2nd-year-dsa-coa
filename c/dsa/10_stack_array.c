/*
 * 10 - Stack Using an Array (Push, Pop, Peek)
 * ---------------------------------------------
 * What is this?  A STACK: a pile where you can only add (push) or
 * remove (pop) from the TOP -- Last In, First Out (LIFO), like a
 * stack of plates. Here the pile is an array with a `top` index.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Stacks). Stacks
 * are used for function calls, undo, and expression evaluation
 * (files 12-14 build directly on this one).
 * How it works: `top` starts at -1 (empty). Push puts a value at
 * top+1; pop takes the value at top and moves top down. Trying to
 * push a full stack is "overflow"; popping an empty one is
 * "underflow" -- both are checked, never ignored.
 *
 * Time complexity: push, pop, peek are all O(1).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

#define MAX 5   /* small on purpose, so overflow is easy to see */

/* The stack itself: an array plus the index of the top element. */
typedef struct {
    int arr[MAX];
    int top;      /* -1 means empty; MAX-1 means full */
} Stack;

void init(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

/* Push: put `value` on top. Does nothing (and warns) if full. */
void push(Stack *s, int value) {
    if (isFull(s)) {
        printf("   Push %d: OVERFLOW -- stack is full!\n", value);
        return;
    }
    s->top++;                  /* move top up... */
    s->arr[s->top] = value;    /* ...then store the value there */
    printf("   Push %d (top is now %d).\n", value, s->top);
}

/* Pop: remove and return the top value; returns -1 if empty. */
int pop(Stack *s) {
    int value;
    if (isEmpty(s)) {
        printf("   Pop: UNDERFLOW -- stack is empty!\n");
        return -1;
    }
    value = s->arr[s->top];    /* read the top value... */
    s->top--;                  /* ...then move top down */
    return value;
}

/* Peek: look at the top value WITHOUT removing it. */
int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("   Peek: stack is empty.\n");
        return -1;
    }
    return s->arr[s->top];
}

/* Print the stack from bottom to top. */
void display(Stack *s) {
    int i;
    printf("   Stack (bottom -> top): [ ");
    for (i = 0; i <= s->top; i++) {
        printf("%d ", s->arr[i]);
    }
    printf("]\n");
}

int main(void) {
    Stack s;
    init(&s);

    printf("=== 10 - Stack Using an Array (Unit 2) ===\n\n");
    printf("Stack size is %d (small, so overflow shows up fast).\n\n", MAX);

    printf("1) Push 10, 20, 30:\n");
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    display(&s);

    printf("\n2) Peek (look at the top without removing it): %d\n", peek(&s));
    display(&s);

    printf("\n3) Pop twice:\n");
    printf("   Popped: %d\n", pop(&s));
    printf("   Popped: %d\n", pop(&s));
    display(&s);

    printf("\n4) Push until overflow (60, 70, 80, 90, 100):\n");
    push(&s, 60);
    push(&s, 70);
    push(&s, 80);
    push(&s, 90);
    push(&s, 100);   /* this one should overflow */
    display(&s);

    printf("\n5) Pop everything, then one extra pop (underflow):\n");
    while (!isEmpty(&s)) {
        printf("   Popped: %d\n", pop(&s));
    }
    pop(&s);   /* underflow demo */

    printf("\nKey idea: LIFO -- the last thing pushed is the first\n"
           "thing popped. That single rule is the whole stack.\n");
    return 0;
}
