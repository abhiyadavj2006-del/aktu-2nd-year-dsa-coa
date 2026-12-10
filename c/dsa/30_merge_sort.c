/*
 * 30_merge_sort.c  (AKTU KCS-301 / BCS-301, Unit 3 - Sorting)
 * --------------------------------------------------------------------------
 * WHAT: Merge Sort - a divide-and-conquer sort. Split the array in half
 *       again and again until each piece has one element (already sorted),
 *       then merge the pieces back together in order.
 * WHY IT MATTERS: The first divide-and-conquer sort in the syllabus and a
 *       very common exam question (trace + complexity). It always runs in
 *       O(n log n), even in the worst case, and it is stable.
 * HOW IT WORKS: Recursively sort the left half and right half, then
 *       merge the two sorted halves by always picking the smaller front
 *       element. Needs a temporary array for merging.
 *
 * Time complexity: Best O(n log n), Average O(n log n), Worst O(n log n)
 * Space complexity: O(n) - extra temporary array.
 */
#include <stdio.h>

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* Merge two sorted halves arr[left..mid] and arr[mid+1..right]
 * into one sorted piece. Uses a temporary array. */
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;        /* size of left half */
    int n2 = right - mid;           /* size of right half */
    int L[100], R[100];             /* temporary copies of the halves */

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    /* Walk through both halves, always copying the smaller front
     * element back into the original array. */
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])           /* <= keeps equal elements in order (stable) */
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    /* Copy any leftovers (one half may run out first). */
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

/* Merge Sort: split in half, sort each half, merge them back. */
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);       /* sort left half */
        mergeSort(arr, mid + 1, right);  /* sort right half */
        merge(arr, left, mid, right);    /* merge the two halves */
    }
}

int main(void) {
    /* Same demo array as files 27-33. */
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("=== Merge Sort (Divide and Conquer) ===\n");
    printf("Before sorting: ");
    printArray(arr, n);

    mergeSort(arr, 0, n - 1);

    printf("After sorting:  ");
    printArray(arr, n);
    printf("Complexity: Best O(n log n), Average O(n log n), Worst O(n log n)\n");
    return 0;
}
