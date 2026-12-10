/*
 * 24 - Binary Search (Iterative and Recursive)
 * ----------------------------------------------
 * What is this?  The fast way to search a SORTED array: look at
 * the middle element. If the key is smaller, it must be in the
 * left half; if bigger, in the right half. Repeat -- each step
 * throws away half of what is left.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 3 (Searching).
 * Binary search is the single most important search algorithm:
 * O(log n) instead of O(n). A million elements take ~20 steps.
 * How it works: keep `low` and `high` bounds. mid = (low+high)/2.
 * Compare arr[mid] with the key and move the bound. Stop when
 * found, or when low passes high (key absent). The recursive
 * version does the same thing by calling itself on one half.
 *
 * Time complexity: O(log n). Needs a SORTED array. Space O(1)
 * iterative, O(log n) recursive (call stack).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

/* Iterative binary search. Returns index or -1. Counts comparisons. */
int binary_search_iterative(int arr[], int n, int key, int *comparisons) {
    int low = 0, high = n - 1, mid;
    *comparisons = 0;
    while (low <= high) {
        mid = (low + high) / 2;
        (*comparisons)++;
        printf("   low=%d high=%d mid=%d arr[mid]=%d\n", low, high, mid, arr[mid]);
        if (arr[mid] == key) {
            return mid;              /* found it */
        } else if (key < arr[mid]) {
            high = mid - 1;          /* key must be in the left half */
        } else {
            low = mid + 1;           /* key must be in the right half */
        }
    }
    return -1;                       /* low passed high: absent */
}

/* Recursive binary search on arr[low..high]. */
int binary_search_recursive(int arr[], int low, int high, int key,
                            int *comparisons) {
    int mid;
    if (low > high) {
        return -1;                   /* empty range: absent */
    }
    mid = (low + high) / 2;
    (*comparisons)++;
    if (arr[mid] == key) {
        return mid;
    } else if (key < arr[mid]) {
        return binary_search_recursive(arr, low, mid - 1, key, comparisons);
    } else {
        return binary_search_recursive(arr, mid + 1, high, key, comparisons);
    }
}

int main(void) {
    /* A SORTED array -- binary search does NOT work without this. */
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = 10;
    int key, index, comparisons, i;

    printf("=== 24 - Binary Search (Unit 3) ===\n\n");
    printf("Sorted array: [ ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n\n");

    key = 23;
    printf("Iterative search for %d:\n", key);
    index = binary_search_iterative(arr, n, key, &comparisons);
    printf("   -> found at index %d after %d comparison(s).\n\n", index, comparisons);

    key = 23;
    comparisons = 0;
    printf("Recursive search for %d:\n", key);
    index = binary_search_recursive(arr, 0, n - 1, key, &comparisons);
    printf("   -> found at index %d after %d comparison(s).\n\n", index, comparisons);

    key = 99;
    printf("Iterative search for %d (absent):\n", key);
    index = binary_search_iterative(arr, n, key, &comparisons);
    printf("   -> not found (index %d) after %d comparison(s).\n\n", index, comparisons);

    printf("Compare: linear search (file 22) would need up to 10\n"
           "comparisons here; binary search needed only 3-4. For\n"
           "1,000,000 elements that is ~20 steps vs 1,000,000.\n"
           "The price: the array MUST be sorted first.\n");
    return 0;
}
