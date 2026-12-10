/*
 * 21 - Priority Queue (Insert / Delete-Max)
 * -------------------------------------------
 * What is this?  A queue where every element has a PRIORITY, and
 * the element with the HIGHEST priority leaves first -- not the
 * one that arrived first. (Think of a hospital emergency room:
 * the most serious patient is treated first.)
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Queues). Priority
 * queues run CPU scheduling and Dijkstra's shortest-path algorithm.
 * How it works (simple version, good for learning): keep the
 * elements in an array SORTED by priority, highest first. Insert
 * walks along to find the right place and shifts the rest right;
 * delete-max just takes element 0. (A heap does this faster --
 * that comes in Unit 4/5 -- but this version shows the idea
 * with code you already know from file 01.)
 *
 * Time complexity: insert O(n) (shifting), delete-max O(1),
 * peek-max O(1). A heap improves insert/delete to O(log n).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

#define MAX 10

/* One queue element: a value and its priority (bigger = more urgent). */
typedef struct {
    int value;
    int priority;
} Item;

/* The queue: items sorted by priority, highest first, plus a count. */
typedef struct {
    Item items[MAX];
    int n;   /* how many items are in the queue */
} PQueue;

void init(PQueue *pq) {
    pq->n = 0;
}

int isEmpty(PQueue *pq) {
    return pq->n == 0;
}

int isFull(PQueue *pq) {
    return pq->n == MAX;
}

/* Insert: find the right spot (keep highest priority first) and
   shift everything after it one place to the right. */
void insert(PQueue *pq, int value, int priority) {
    int i;
    if (isFull(pq)) {
        printf("   Insert (%d, priority %d): OVERFLOW -- queue is full!\n",
               value, priority);
        return;
    }
    /* Step 1: find the first item with LOWER priority than the new one. */
    i = pq->n - 1;
    while (i >= 0 && pq->items[i].priority < priority) {
        pq->items[i + 1] = pq->items[i];   /* shift it right */
        i--;
    }
    /* Step 2: the gap at i+1 is the new item's place. */
    pq->items[i + 1].value = value;
    pq->items[i + 1].priority = priority;
    pq->n++;
    printf("   Insert value %d with priority %d.\n", value, priority);
}

/* Delete-max: remove and return the highest-priority value (item 0). */
int delete_max(PQueue *pq) {
    int value, i;
    if (isEmpty(pq)) {
        printf("   Delete-max: UNDERFLOW -- queue is empty!\n");
        return -1;
    }
    value = pq->items[0].value;
    /* Shift everything left to close the gap. */
    for (i = 0; i < pq->n - 1; i++) {
        pq->items[i] = pq->items[i + 1];
    }
    pq->n--;
    return value;
}

/* Peek-max: look at the highest-priority value without removing it. */
int peek_max(PQueue *pq) {
    if (isEmpty(pq)) {
        printf("   Peek: queue is empty.\n");
        return -1;
    }
    return pq->items[0].value;
}

/* Print the queue in priority order. */
void display(PQueue *pq) {
    int i;
    printf("   Queue (highest priority first): ");
    for (i = 0; i < pq->n; i++) {
        printf("[value=%d, prio=%d] ", pq->items[i].value, pq->items[i].priority);
    }
    printf("\n");
}

int main(void) {
    PQueue pq;
    init(&pq);

    printf("=== 21 - Priority Queue (Unit 2) ===\n\n");
    printf("Higher number = higher priority. Items leave in priority\n"
           "order, NOT in arrival order.\n\n");

    printf("1) Insert (value, priority): (10,1), (30,3), (20,2), (40,5):\n");
    insert(&pq, 10, 1);
    insert(&pq, 30, 3);
    insert(&pq, 20, 2);
    insert(&pq, 40, 5);
    display(&pq);

    printf("\n2) Peek-max (highest priority, without removing): %d\n", peek_max(&pq));

    printf("\n3) Delete-max three times -- watch the order:\n");
    printf("   Deleted: %d  (priority 5 -- the most urgent)\n", delete_max(&pq));
    printf("   Deleted: %d  (priority 3)\n", delete_max(&pq));
    printf("   Deleted: %d  (priority 2)\n", delete_max(&pq));
    display(&pq);

    printf("\n4) Insert (50, 4) -- it jumps ahead of (10, 1):\n");
    insert(&pq, 50, 4);
    display(&pq);

    printf("\n5) Delete everything, then one extra delete (underflow):\n");
    while (!isEmpty(&pq)) {
        printf("   Deleted: %d\n", delete_max(&pq));
    }
    delete_max(&pq);

    printf("\nNote: this sorted-array version is the easiest to learn.\n"
           "A heap (later units) does the same job in O(log n) per\n"
           "operation instead of O(n) -- same idea, faster structure.\n");
    return 0;
}
