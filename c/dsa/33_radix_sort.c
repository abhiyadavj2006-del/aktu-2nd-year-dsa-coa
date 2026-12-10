/*
 * 33_radix_sort.c  (AKTU KCS-301 / BCS-301, Unit 3 - Sorting)
 * --------------------------------------------------------------------------
 * WHAT: Radix Sort - a NON-comparison sort. It sorts numbers digit by
 *       digit, starting from the units place, using Counting Sort for
 *       each digit. Numbers with the same digit keep their previous
 *       order (stable), so after the last digit everything is sorted.
 * WHY IT MATTERS: The only non-comparison sort in Unit 3 - an exam
 *       favourite because it breaks the O(n log n) barrier for numbers
 *       with few digits. Shows that "compare and swap" is not the only
 *       way to sort.
 * HOW IT WORKS: Find the biggest number to know how many digits to
 *       process. For each place (1, 10, 100, ...), run Counting Sort on
 *       that digit only. After the most significant digit, the array
 *       is fully sorted.
 *
 * Time complexity: O(d * (n + k)) where d = digits, k = 10 (base 10)
 *       Best/Average/Worst are all the same - it never compares elements.
 * Space complexity: O(n + k) - extra output array.
 */
#include <stdio.h>

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* Find the largest value so we know how many digits to process. */
int getMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > max)
            max = arr[i];
    return max;
}

/* Counting Sort on ONE digit place (exp = 1 for units, 10 for tens...).
 * Stable: equal digits keep their earlier order, which is what makes
 * Radix Sort work. */
void countingSortByDigit(int arr[], int n, int exp) {
    int output[100];                /* sorted result for this digit */
    int count[10] = {0};            /* how many of each digit 0-9 */

    /* Count how many numbers have each digit at this place. */
    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;

    /* Turn counts into positions: count[d] becomes "how many numbers
     * have a digit <= d", i.e. where digit d ends in the output. */
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    /* Walk BACKWARDS so equal digits keep their order (stability). */
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }
    /* Copy the sorted-by-this-digit result back. */
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
}

/* Radix Sort: sort by units, then tens, then hundreds, ... */
void radixSort(int arr[], int n) {
    int max = getMax(arr, n);
    for (int exp = 1; max / exp > 0; exp *= 10) {
        countingSortByDigit(arr, n, exp);
        printf("  After sorting by %s place: ", (exp == 1) ? "units" : (exp == 10) ? "tens" : "hundreds");
        printArray(arr, n);
    }
}

int main(void) {
    /* Same demo array as files 27-33. */
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("=== Radix Sort (non-comparison sort) ===\n");
    printf("Before sorting: ");
    printArray(arr, n);

    radixSort(arr, n);

    printf("After sorting:  ");
    printArray(arr, n);
    printf("Complexity: O(d * (n + k)) - same in best, average and worst cases\n");
    return 0;
}
