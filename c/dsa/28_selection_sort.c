/*
 * 28_selection_sort.c  (AKTU KCS-301 / BCS-301, Unit 3 - Sorting)
 * --------------------------------------------------------------------------
 * WHAT: Selection Sort - in each pass, find the SMALLEST element in the
 *       unsorted part and swap it into its correct place at the front.
 * WHY IT MATTERS: A standard AKTU Unit 3 sorting topic. It is the sort
 *       that makes the fewest swaps (at most n-1), so it is easy to trace
 *       by hand in an exam.
 * HOW IT WORKS: Keep a boundary between sorted (left) and unsorted
 *       (right). Scan the unsorted part for its minimum, swap it with
 *       the first unsorted element, move the boundary one step right.
 *
 * Time complexity: Best O(n^2), Average O(n^2), Worst O(n^2)
 *       (it always scans the whole unsorted part, sorted or not)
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

/* Selection Sort: position i gets the smallest of arr[i..n-1]. */
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;           /* assume arr[i] is the smallest */
        /* Scan the rest to find the real minimum. */
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        /* Put the minimum in place (one swap per pass, at most). */
        if (minIndex != i)
            swap(&arr[i], &arr[minIndex]);
        printf("  After pass %d (placed %d): ", i + 1, arr[i]);
        printArray(arr, n);
    }
}

int main(void) {
    /* Same demo array as files 27-33. */
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("=== Selection Sort ===\n");
    printf("Before sorting: ");
    printArray(arr, n);

    selectionSort(arr, n);

    printf("After sorting:  ");
    printArray(arr, n);
    printf("Complexity: Best O(n^2), Average O(n^2), Worst O(n^2)\n");
    return 0;
}
