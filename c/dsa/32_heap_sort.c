/*
 * 32_heap_sort.c  (AKTU KCS-301 / BCS-301, Unit 3 - Sorting)
 * --------------------------------------------------------------------------
 * WHAT: Heap Sort - turn the array into a MAX-HEAP (a binary tree where
 *       every parent is bigger than its children), then repeatedly take
 *       the biggest element (the root) and put it at the end.
 * WHY IT MATTERS: The last comparison sort of Unit 3. It connects sorting
 *       to the heap data structure (Unit 4) and always runs in
 *       O(n log n) with no extra array, unlike Merge Sort.
 * HOW IT WORKS: (1) HEAPIFY builds a max-heap from the array. (2) Swap
 *       the root (largest) with the last unsorted element, shrink the
 *       heap by one, heapify the root again. Repeat until sorted.
 *
 * Time complexity: Best O(n log n), Average O(n log n), Worst O(n log n)
 * Space complexity: O(1) - sorts in place. Not stable.
 */
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* Heapify: fix the subtree rooted at i so it obeys the max-heap rule
 * (parent >= both children). n is the size of the heap right now. */
void heapify(int arr[], int n, int i) {
    int largest = i;                /* start by assuming root is largest */
    int left = 2 * i + 1;           /* left child index */
    int right = 2 * i + 2;          /* right child index */

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    /* If a child was bigger, swap it up and fix the subtree below. */
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

/* Heap Sort: build a max-heap, then pull the maximum out one by one. */
void heapSort(int arr[], int n) {
    /* Step 1: build the max-heap (start from the last parent). */
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    printf("  Max-heap built: ");
    printArray(arr, n);

    /* Step 2: move the root (largest) to the end, heapify again. */
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);     /* root -> its final place */
        printf("  Placed %d at the end: ", arr[i]);
        printArray(arr, n);
        heapify(arr, i, 0);         /* fix the smaller heap */
    }
}

int main(void) {
    /* Same demo array as files 27-33. */
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("=== Heap Sort ===\n");
    printf("Before sorting: ");
    printArray(arr, n);

    heapSort(arr, n);

    printf("After sorting:  ");
    printArray(arr, n);
    printf("Complexity: Best O(n log n), Average O(n log n), Worst O(n log n)\n");
    return 0;
}
