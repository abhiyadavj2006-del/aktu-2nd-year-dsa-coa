/*
 * 27_bubble_sort.c  (AKTU KCS-301 / BCS-301, Unit 3 - Sorting)
 * --------------------------------------------------------------------------
 * WHAT: Bubble Sort - the simplest sorting algorithm. It repeatedly walks
 *       through the array and swaps any two neighbours that are in the
 *       wrong order, so the biggest unsorted element "bubbles up" to the
 *       end on every pass.
 * WHY IT MATTERS: The first sorting algorithm in the AKTU syllabus and a
 *       classic exam question. Easy to understand, easy to code - the
 *       perfect starting point before faster sorts.
 * HOW IT WORKS: Compare neighbours, swap if out of order. After pass 1
 *       the largest element is at the end; after pass 2 the second
 *       largest, and so on. Stop early if a full pass makes no swaps.
 *
 * Time complexity: Best O(n) (already sorted), Average O(n^2), Worst O(n^2)
 * Space complexity: O(1) - sorts in place.
 */
#include <stdio.h>

/* Swap two numbers. */
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Print the array in one line. */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* Bubble Sort: n-1 passes, each pass pushes the largest remaining
 * element to its final place at the right end. */
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;  /* did this pass change anything? */
        /* Last 'pass' elements are already sorted, so skip them. */
        for (int i = 0; i < n - 1 - pass; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                swapped = 1;
            }
        }
        printf("  After pass %d: ", pass + 1);
        printArray(arr, n);
        if (swapped == 0) {
            printf("  (No swaps - array already sorted, stopping early)\n");
            break;
        }
    }
}

int main(void) {
    /* Same demo array used by every sorting program (files 27-33),
     * so results can be compared across algorithms. */
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("=== Bubble Sort ===\n");
    printf("Before sorting: ");
    printArray(arr, n);

    bubbleSort(arr, n);

    printf("After sorting:  ");
    printArray(arr, n);
    printf("Complexity: Best O(n), Average O(n^2), Worst O(n^2)\n");
    return 0;
}
