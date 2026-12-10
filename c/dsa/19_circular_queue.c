/*
 * 19 - Circular Queue (Array Queue with Wrap-Around)
 * ---------------------------------------------------
 * What is this?  The fix for the flaw in file 17: in a simple
 * array queue, dequeued slots at the front are wasted forever.
 * A CIRCULAR queue reuses them -- when `rear` reaches the end of
 * the array, it wraps back around to index 0.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Queues). The
 * circular queue is the standard exam question on queues, and it
 * is how real buffers (print spoolers, streaming) actually work.
 * How it works: every step forward uses modulo: next = (i+1) % MAX.
 * Empty is front == -1; full is (rear+1) % MAX == front. That one
 * modulo is the whole trick -- the array behaves like a ring.
 *
 * Time complexity: enqueue, dequeue, front are all O(1).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

#define MAX 5   /* small on purpose, so wrap-around is easy to see */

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
    /* Full when the next rear slot would be the front slot. */
    return (q->rear + 1) % MAX == q->front;
}

/* Enqueue: add at the rear, wrapping around if needed. */
void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("   Enqueue %d: OVERFLOW -- queue is full!\n", value);
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    /* The % MAX makes rear wrap from MAX-1 back to 0. */
    q->rear = (q->rear + 1) % MAX;
    q->arr[q->rear] = value;
    printf("   Enqueue %d (front=%d, rear=%d).\n", value, q->front, q->rear);
}

/* Dequeue: remove from the front, wrapping around if needed. */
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
        q->front = (q->front + 1) % MAX;   /* wrap-around step */
    }
    return value;
}

int front_value(Queue *q) {
    if (isEmpty(q)) {
        printf("   Front: queue is empty.\n");
        return -1;
    }
    return q->arr[q->front];
}

/* Print the queue in order, following the wrap-around. */
void display(Queue *q) {
    int i;
    printf("   Queue (front -> rear): [ ");
    if (!isEmpty(q)) {
        i = q->front;
        while (1) {
            printf("%d ", q->arr[i]);
            if (i == q->rear) {
                break;
            }
            i = (i + 1) % MAX;
        }
    }
    printf("]  (array slots: ");
    for (i = 0; i < MAX; i++) {
        printf("%d ", q->arr[i]);
    }
    printf(")\n");
}

int main(void) {
    Queue q;
    init(&q);

    printf("=== 19 - Circular Queue (Unit 2) ===\n\n");
    printf("Queue size is %d. Watch front/rear wrap around.\n\n", MAX);

    printf("1) Enqueue 10, 20, 30, 40, 50 (fills the queue):\n");
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    enqueue(&q, 40);
    enqueue(&q, 50);
    display(&q);

    printf("\n2) Enqueue 60 now: should overflow (queue really is full).\n");
    enqueue(&q, 60);

    printf("\n3) Dequeue twice (10, 20 leave; slots 0, 1 become free):\n");
    printf("   Dequeued: %d\n", dequeue(&q));
    printf("   Dequeued: %d\n", dequeue(&q));
    display(&q);

    printf("\n4) Enqueue 60, 70 -- they WRAP AROUND into slots 0 and 1!\n"
           "   (In file 17 this overflowed. Here the space is reused.)\n");
    enqueue(&q, 60);
    enqueue(&q, 70);
    display(&q);

    printf("\n5) Front element: %d\n", front_value(&q));
    printf("   Dequeue everything:\n");
    while (!isEmpty(&q)) {
        printf("   Dequeued: %d\n", dequeue(&q));
    }

    printf("\nKey idea: (index + 1) %% MAX turns a straight array into\n"
           "a ring. One line of modulo fixes the wasted-space flaw.\n");
    return 0;
}
