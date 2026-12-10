/*
 * 29_insertion_sort.c  (AKTU KCS-301 / BCS-301, Unit 3 - Sorting)
 * --------------------------------------------------------------------------
 * WHAT: Insertion Sort - like sorting a hand of playing cards. Take one
 *       card at a time and slide it into its correct place among the
 *       cards already sorted.
 * WHY IT MATTERS: An AKTU Unit 3 must-know. It is the fastest simple sort
 *       for small or nearly-sorted data, and it is STABLE (equal elements
 *       keep their order).
 * HOW IT WORKS: The left part of the array is always sorted. Pick the
 *       next element (the "key"), shift larger elements one step right
 *       to make room, and drop the key into the gap.
 *
 * Time complexity: Best O(n) (already sorted), Average O(n^2), Worst O(n^2)
 * Space complexity: O(1) - sorts in place. Stable.
 */
#include <stdio.h>

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* Insertion Sort: grow the sorted left part one element at a time. */
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];           /* the card we are about to place */
        int j = i - 1;
        /* Shift every element bigger than key one step to the right. */
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;           /* drop the key into its gap */
        printf("  After inserting %d: ", key);
        printArray(arr, n);
    }
}

int main(void) {
    /* Same demo array as files 27-33. */
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("=== Insertion Sort ===\n");
    printf("Before sorting: ");
    printArray(arr, n);

    insertionSort(arr, n);

    printf("After sorting:  ");
    printArray(arr, n);
    printf("Complexity: Best O(n), Average O(n^2), Worst O(n^2)\n");
    return 0;
}
