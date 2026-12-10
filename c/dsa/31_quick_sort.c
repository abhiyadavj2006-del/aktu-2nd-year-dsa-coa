/*
 * 31_quick_sort.c  (AKTU KCS-301 / BCS-301, Unit 3 - Sorting)
 * --------------------------------------------------------------------------
 * WHAT: Quick Sort - pick one element as the PIVOT, put every smaller
 *       element on its left and every bigger one on its right, then sort
 *       the two sides the same way. The fastest sort in practice.
 * WHY IT MATTERS: The most asked sorting question in AKTU exams - pivot
 *       choice, partitioning and the O(n log n) vs O(n^2) cases. It is
 *       also the sort most libraries actually use.
 * HOW IT WORKS: PARTITION picks the last element as pivot and walks the
 *       array swapping smaller elements to the front, so the pivot lands
 *       in its final place. Then Quick Sort recurses on the left part
 *       and the right part.
 *
 * Time complexity: Best O(n log n), Average O(n log n), Worst O(n^2)
 *       (worst case happens when the pivot is always the smallest/largest)
 * Space complexity: O(log n) for the recursion stack. Not stable.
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

/* Partition: put the pivot (last element) in its final place.
 * Everything left of it is smaller, everything right is bigger.
 * Returns the pivot's final index. */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];          /* pivot = last element */
    int i = low - 1;                /* boundary of "smaller than pivot" */
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);  /* drop the pivot into its place */
    return i + 1;
}

/* Quick Sort: partition, then sort the two sides. */
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        printf("  Pivot %d placed at index %d\n", arr[pi], pi);
        quickSort(arr, low, pi - 1);   /* sort left side */
        quickSort(arr, pi + 1, high);  /* sort right side */
    }
}

int main(void) {
    /* Same demo array as files 27-33. */
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("=== Quick Sort ===\n");
    printf("Before sorting: ");
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    printf("After sorting:  ");
    printArray(arr, n);
    printf("Complexity: Best O(n log n), Average O(n log n), Worst O(n^2)\n");
    return 0;
}
