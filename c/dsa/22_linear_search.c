/*
 * 22 - Linear Search (Sequential Search, Comparisons Counted)
 * ------------------------------------------------------------
 * What is this?  The simplest search: start at the first element
 * and check them one by one until you find the key -- or run out
 * of elements. Also called sequential search.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 3 (Searching).
 * It is the baseline every other search is compared against, and
 * it is the ONLY search that works on an unsorted array.
 * How it works: a single loop with a counter. Every time we compare
 * arr[i] with the key, we count one comparison, so the learner can
 * see exactly how much work the search did.
 *
 * Time complexity: best O(1) (first element), worst O(n) (absent
 * or last), average O(n/2). Space O(1).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

/* Search for `key`. Returns the index, or -1 if absent.
   `comparisons` counts how many elements were checked. */
int linear_search(int arr[], int n, int key, int *comparisons) {
    int i;
    *comparisons = 0;
    for (i = 0; i < n; i++) {
        (*comparisons)++;          /* one more comparison made */
        if (arr[i] == key) {
            return i;              /* found it */
        }
    }
    return -1;                     /* checked everything: not here */
}

void display(int arr[], int n) {
    int i;
    printf("[ ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("]");
}

int main(void) {
    /* An UNSORTED array on purpose -- linear search does not care. */
    int arr[] = {34, 7, 23, 32, 5, 62, 32, 2};
    int n = 8;
    int key, index, comparisons;

    printf("=== 22 - Linear Search (Unit 3) ===\n\n");
    printf("Array (unsorted): ");
    display(arr, n);
    printf("\n\n");

    /* Best case: the key is the very first element. */
    key = 34;
    index = linear_search(arr, n, key, &comparisons);
    printf("Search %d: found at index %d after %d comparison(s) -- best case.\n",
           key, index, comparisons);

    /* Middle case. */
    key = 5;
    index = linear_search(arr, n, key, &comparisons);
    printf("Search %d: found at index %d after %d comparison(s).\n",
           key, index, comparisons);

    /* Worst case: the key is absent, so every element is checked. */
    key = 99;
    index = linear_search(arr, n, key, &comparisons);
    printf("Search %d: not found (index %d) after %d comparison(s) -- worst case.\n",
           key, index, comparisons);

    /* Duplicate value: linear search finds the FIRST occurrence. */
    key = 32;
    index = linear_search(arr, n, key, &comparisons);
    printf("Search %d: found at index %d after %d comparison(s)\n"
           "   (note: 32 also sits at index 6 -- linear search returns\n"
           "   the FIRST match it meets).\n", key, index, comparisons);

    printf("\nKey idea: no sorting needed, but in the worst case you\n"
           "check every element. That O(n) cost is what binary search\n"
           "(file 24) improves on -- for sorted arrays only.\n");
    return 0;
}
