/*
 * 20 - Deque (Double-Ended Queue)
 * --------------------------------
 * What is this?  A DEQUE (pronounced "deck"): a queue where you can
 * insert AND delete at BOTH ends -- front and rear. It is a stack
 * and a queue combined: use one end only and it behaves like a
 * stack; use opposite ends and it behaves like a queue.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Queues). Deques
 * are used in sliding-window problems, undo/redo, and scheduling.
 * How it works: a circular array (like file 19) with four
 * operations: insert_front, insert_rear, delete_front, delete_rear.
 * Moving `front` backwards also wraps: (front - 1 + MAX) % MAX.
 *
 * Time complexity: all four operations are O(1).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

#define MAX 5

typedef struct {
    int arr[MAX];
    int front;   /* index of the first element (-1 = empty) */
    int rear;    /* index of the last element (-1 = empty) */
} Deque;

void init(Deque *dq) {
    dq->front = -1;
    dq->rear = -1;
}

int isEmpty(Deque *dq) {
    return dq->front == -1;
}

int isFull(Deque *dq) {
    return (dq->rear + 1) % MAX == dq->front;
}

/* Insert at the REAR (same as an ordinary enqueue). */
void insert_rear(Deque *dq, int value) {
    if (isFull(dq)) {
        printf("   Insert rear %d: OVERFLOW -- deque is full!\n", value);
        return;
    }
    if (isEmpty(dq)) {
        dq->front = 0;
    }
    dq->rear = (dq->rear + 1) % MAX;
    dq->arr[dq->rear] = value;
    printf("   Insert rear %d (front=%d, rear=%d).\n", value, dq->front, dq->rear);
}

/* Insert at the FRONT: move front one step BACKWARDS (with wrap). */
void insert_front(Deque *dq, int value) {
    if (isFull(dq)) {
        printf("   Insert front %d: OVERFLOW -- deque is full!\n", value);
        return;
    }
    if (isEmpty(dq)) {
        dq->front = 0;
        dq->rear = 0;
    } else {
        /* Step backwards, wrapping from 0 to MAX-1. */
        dq->front = (dq->front - 1 + MAX) % MAX;
    }
    dq->arr[dq->front] = value;
    printf("   Insert front %d (front=%d, rear=%d).\n", value, dq->front, dq->rear);
}

/* Delete from the FRONT (same as an ordinary dequeue). */
int delete_front(Deque *dq) {
    int value;
    if (isEmpty(dq)) {
        printf("   Delete front: UNDERFLOW -- deque is empty!\n");
        return -1;
    }
    value = dq->arr[dq->front];
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else {
        dq->front = (dq->front + 1) % MAX;
    }
    return value;
}

/* Delete from the REAR: move rear one step backwards (with wrap). */
int delete_rear(Deque *dq) {
    int value;
    if (isEmpty(dq)) {
        printf("   Delete rear: UNDERFLOW -- deque is empty!\n");
        return -1;
    }
    value = dq->arr[dq->rear];
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else {
        dq->rear = (dq->rear - 1 + MAX) % MAX;
    }
    return value;
}

/* Print the deque from front to rear, following the wrap-around. */
void display(Deque *dq) {
    int i;
    printf("   Deque (front -> rear): [ ");
    if (!isEmpty(dq)) {
        i = dq->front;
        while (1) {
            printf("%d ", dq->arr[i]);
            if (i == dq->rear) {
                break;
            }
            i = (i + 1) % MAX;
        }
    }
    printf("]\n");
}

int main(void) {
    Deque dq;
    init(&dq);

    printf("=== 20 - Deque (Double-Ended Queue) (Unit 2) ===\n\n");

    printf("1) Insert 10, 20 at the rear:\n");
    insert_rear(&dq, 10);
    insert_rear(&dq, 20);
    display(&dq);

    printf("\n2) Insert 5, 1 at the FRONT (they jump the queue):\n");
    insert_front(&dq, 5);
    insert_front(&dq, 1);
    display(&dq);

    printf("\n3) Delete from the front: %d (the 1 leaves first)\n", delete_front(&dq));
    printf("   Delete from the rear:  %d (the 20 leaves from the back)\n", delete_rear(&dq));
    display(&dq);

    printf("\n4) As a stack: insert_rear + delete_rear = LIFO.\n"
           "   As a queue: insert_rear + delete_front = FIFO.\n"
           "   A deque can do both -- that is its power.\n");

    printf("\n5) Delete everything, then one extra delete (underflow):\n");
    while (!isEmpty(&dq)) {
        printf("   Deleted from front: %d\n", delete_front(&dq));
    }
    delete_front(&dq);

    return 0;
}
