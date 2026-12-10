/*
 * 18 - Queue Using a Linked List (Enqueue, Dequeue, Front, Rear)
 * -----------------------------------------------------------------
 * What is this?  The same QUEUE idea as file 17 (FIFO: first in,
 * first out), but built on a linked list instead of an array.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Queues). The
 * exam often asks for both implementations and their comparison.
 * How it works: keep TWO pointers -- `front` (head of the list)
 * and `rear` (tail of the list). Enqueue adds a node at the rear;
 * dequeue removes the node at the front. No fixed size, so no
 * overflow, and no wasted space like the array version (file 17).
 *
 * Time complexity: enqueue, dequeue, front are all O(1).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>
#include <stdlib.h>

/* One node: data + pointer to the next node in the queue. */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* The queue: pointers to the front node and the rear node. */
typedef struct {
    Node *front;
    Node *rear;
} Queue;

void init(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

int isEmpty(Queue *q) {
    return q->front == NULL;
}

/* Enqueue: add a new node at the REAR of the queue. */
void enqueue(Queue *q, int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Enqueue %d: memory full!\n", value);
        return;
    }
    p->data = value;
    p->next = NULL;   /* new rear node points to nothing */
    if (isEmpty(q)) {
        /* First element: it is both the front and the rear. */
        q->front = p;
        q->rear = p;
    } else {
        q->rear->next = p;   /* link it after the old rear... */
        q->rear = p;         /* ...and it becomes the new rear */
    }
    printf("   Enqueue %d.\n", value);
}

/* Dequeue: remove the FRONT node and return its value. */
int dequeue(Queue *q) {
    Node *temp;
    int value;
    if (isEmpty(q)) {
        printf("   Dequeue: UNDERFLOW -- queue is empty!\n");
        return -1;
    }
    temp = q->front;
    value = temp->data;
    q->front = temp->next;   /* the next node becomes the new front */
    if (q->front == NULL) {
        q->rear = NULL;      /* that was the last node: rear too */
    }
    free(temp);
    return value;
}

/* Front: look at the first element without removing it. */
int front_value(Queue *q) {
    if (isEmpty(q)) {
        printf("   Front: queue is empty.\n");
        return -1;
    }
    return q->front->data;
}

/* Print the queue from front to rear. */
void display(Queue *q) {
    Node *temp = q->front;
    printf("   Queue (front -> rear): ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void free_queue(Queue *q) {
    Node *temp;
    while (q->front != NULL) {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    q->rear = NULL;
}

int main(void) {
    Queue q;
    init(&q);

    printf("=== 18 - Queue Using a Linked List (Unit 2) ===\n\n");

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

    printf("\n4) Enqueue 40, 50, 60, 70, 80 -- no fixed size, no overflow:\n");
    enqueue(&q, 40);
    enqueue(&q, 50);
    enqueue(&q, 60);
    enqueue(&q, 70);
    enqueue(&q, 80);
    display(&q);

    printf("\n5) Dequeue everything, then one extra dequeue (underflow):\n");
    while (!isEmpty(&q)) {
        printf("   Dequeued: %d\n", dequeue(&q));
    }
    dequeue(&q);

    printf("\nArray queue (file 17) vs linked queue (this file):\n"
           "  * Array: fixed size, wastes space after dequeues.\n"
           "  * Linked: grows freely, no wasted space, needs malloc.\n"
           "  * Both: enqueue/dequeue are O(1).\n");
    free_queue(&q);
    return 0;
}
