/*
 * 17 - Queue Using an Array (Enqueue, Dequeue, Front, Rear)
 * -----------------------------------------------------------
 * What is this?  A QUEUE: a line where new people join at the BACK
 * (enqueue) and leave from the FRONT (dequeue) -- First In, First
 * Out (FIFO), like a ticket counter queue. The opposite of a stack.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Queues). Queues
 * are used in scheduling, printers, and breadth-first search.
 * How it works: an array with two indices, `front` and `rear`.
 * Enqueue adds at rear+1; dequeue takes arr[front] and moves
 * front forward. Both start at -1 (empty). The weakness of this
 * simple version: after many dequeues the front of the array is
 * wasted space -- file 19 (circular queue) fixes that.
 *
 * Time complexity: enqueue, dequeue, front are all O(1).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

#define MAX 5   /* small on purpose, so "full" is easy to see */

/* The queue: an array, plus front and rear indices. */
typedef struct {
    int arr[MAX];
    int front;   /* index of the first element (-1 = empty) */
    int rear;    /* index of the last element (-1 = empty) */
} Queue;

void init(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

int isFull(Queue *q) {
    return q->rear == MAX - 1;
}

/* Enqueue: add `value` at the rear of the queue. */
void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("   Enqueue %d: OVERFLOW -- queue is full!\n", value);
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;   /* first element: front moves to 0 too */
    }
    q->rear++;
    q->arr[q->rear] = value;
    printf("   Enqueue %d (front=%d, rear=%d).\n", value, q->front, q->rear);
}

/* Dequeue: remove and return the front element. */
int dequeue(Queue *q) {
    int value;
    if (isEmpty(q)) {
        printf("   Dequeue: UNDERFLOW -- queue is empty!\n");
        return -1;
    }
    value = q->arr[q->front];
    if (q->front == q->rear) {
        /* That was the last element: the queue is empty again. */
        q->front = -1;
        q->rear = -1;
    } else {
        q->front++;   /* front moves forward to the next person */
    }
    return value;
}

/* Front: look at the first element without removing it. */
int front_value(Queue *q) {
    if (isEmpty(q)) {
        printf("   Front: queue is empty.\n");
        return -1;
    }
    return q->arr[q->front];
}

/* Print the queue from front to rear. */
void display(Queue *q) {
    int i;
    printf("   Queue (front -> rear): [ ");
    for (i = q->front; i <= q->rear; i++) {
        printf("%d ", q->arr[i]);
    }
    printf("]\n");
}

int main(void) {
    Queue q;
    init(&q);

    printf("=== 17 - Queue Using an Array (Unit 2) ===\n\n");

    printf("1) Enqueue 10, 20, 30:\n");
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    display(&q);

    printf("\n2) Front element (without removing): %d\n", front_value(&q));

    printf("\n3) Dequeue twice (FIFO: 10 leaves first, then 20):\n");
    printf("   Dequeued: %d\n", dequeue(&q));
    printf("   Dequeued: %d\n", dequeue(&q));
    display(&q);

    printf("\n4) Enqueue 40, 50, 60 -- then 70 overflows:\n");
    enqueue(&q, 40);
    enqueue(&q, 50);
    enqueue(&q, 60);
    enqueue(&q, 70);   /* rear hits MAX-1, so this overflows... */
    display(&q);
    printf("   ...even though slots 0 and 1 are empty now! That wasted\n"
           "   space is the flaw of a simple array queue. File 19\n"
           "   (circular queue) fixes it by wrapping around.\n");

    printf("\n5) Dequeue everything, then one extra dequeue (underflow):\n");
    while (!isEmpty(&q)) {
        printf("   Dequeued: %d\n", dequeue(&q));
    }
    dequeue(&q);

    printf("\nKey idea: FIFO -- first in, first out. A stack is LIFO,\n"
           "a queue is FIFO. That one difference changes everything.\n");
    return 0;
}
