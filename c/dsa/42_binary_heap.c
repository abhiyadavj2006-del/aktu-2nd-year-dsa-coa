/*
 * 42_binary_heap.c  (AKTU KCS-301 / BCS-301, Unit 4 - Trees)
 * --------------------------------------------------------------------------
 * WHAT: A binary HEAP - a complete binary tree stored in an array where
 *       every parent is smaller (MIN-heap) or bigger (MAX-heap) than its
 *       children. The smallest (or largest) element is always at the
 *       root, so it can be removed in O(log n).
 * WHY IT MATTERS: The last tree of Unit 4, and the engine behind Heap
 *       Sort (file 32) and priority queues. A standard exam topic:
 *       insert, delete and heapify by hand.
 * HOW IT WORKS: The array layout is the same as file 34: node i has
 *       children 2i+1 and 2i+2. INSERT adds the value at the end and
 *       bubbles it UP while it is smaller (min-heap) than its parent.
 *       EXTRACT removes the root, moves the last element to the root,
 *       and bubbles it DOWN (heapify). HEAPIFY turns any array into a
 *       heap; sorting by repeated extraction is Heap Sort.
 *
 * Time complexity: Insert/extract O(log n); heapify O(n); peek O(1).
 */
#include <stdio.h>

#define MAX 100

/* ---------- MIN-HEAP (smallest element on top) ---------- */
int minHeap[MAX];
int minSize = 0;

void minSwap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Insert into the min-heap: add at the end, bubble up while smaller
 * than the parent. */
void minInsert(int value) {
    minHeap[minSize] = value;
    int i = minSize;
    minSize++;
    while (i > 0 && minHeap[(i - 1) / 2] > minHeap[i]) {
        minSwap(&minHeap[i], &minHeap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

/* Heapify-down for the min-heap: push the element at i down until
 * both its children are bigger than it. */
void minHeapify(int i) {
    int smallest = i;
    int left = 2 * i + 1, right = 2 * i + 2;
    if (left < minSize && minHeap[left] < minHeap[smallest])
        smallest = left;
    if (right < minSize && minHeap[right] < minHeap[smallest])
        smallest = right;
    if (smallest != i) {
        minSwap(&minHeap[i], &minHeap[smallest]);
        minHeapify(smallest);
    }
}

/* Extract the minimum (the root): replace it with the last element
 * and heapify down. */
int minExtract(void) {
    int root = minHeap[0];
    minSize--;
    minHeap[0] = minHeap[minSize];
    minHeapify(0);
    return root;
}

/* ---------- MAX-HEAP (largest element on top) ---------- */
int maxHeap[MAX];
int maxSize = 0;

void maxInsert(int value) {
    maxHeap[maxSize] = value;
    int i = maxSize;
    maxSize++;
    /* Bubble up while BIGGER than the parent. */
    while (i > 0 && maxHeap[(i - 1) / 2] < maxHeap[i]) {
        minSwap(&maxHeap[i], &maxHeap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void maxHeapify(int i) {
    int largest = i;
    int left = 2 * i + 1, right = 2 * i + 2;
    if (left < maxSize && maxHeap[left] > maxHeap[largest])
        largest = left;
    if (right < maxSize && maxHeap[right] > maxHeap[largest])
        largest = right;
    if (largest != i) {
        minSwap(&maxHeap[i], &maxHeap[largest]);
        maxHeapify(largest);
    }
}

int maxExtract(void) {
    int root = maxHeap[0];
    maxSize--;
    maxHeap[0] = maxHeap[maxSize];
    maxHeapify(0);
    return root;
}

void printHeap(int heap[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", heap[i]);
    printf("\n");
}

int main(void) {
    int values[] = {20, 5, 15, 30, 10, 25};
    int n = sizeof(values) / sizeof(values[0]);

    printf("=== Binary Heap: Min-Heap and Max-Heap ===\n");
    printf("Inserting: 20 5 15 30 10 25\n\n");

    for (int i = 0; i < n; i++) {
        minInsert(values[i]);
        maxInsert(values[i]);
    }
    printf("Min-heap array (root = smallest): ");
    printHeap(minHeap, minSize);
    printf("Max-heap array (root = largest):  ");
    printHeap(maxHeap, maxSize);

    printf("\nExtract-min three times: %d %d %d\n",
           minExtract(), minExtract(), minExtract());
    printf("Min-heap now: ");
    printHeap(minHeap, minSize);

    printf("\nExtract-max three times: %d %d %d\n",
           maxExtract(), maxExtract(), maxExtract());
    printf("Max-heap now: ");
    printHeap(maxHeap, maxSize);

    /* Heap sort demo: rebuild the min-heap with all values, then keep
     * extracting the minimum until empty - the values come out in
     * sorted order. That is exactly how Heap Sort works (file 32). */
    printf("\nHeap Sort demo (rebuild heap, extract-min until empty):\n  ");
    minSize = 0;                    /* empty the heap first */
    for (int i = 0; i < n; i++)
        minInsert(values[i]);
    while (minSize > 0)
        printf("%d ", minExtract());
    printf("\n");
    return 0;
}
