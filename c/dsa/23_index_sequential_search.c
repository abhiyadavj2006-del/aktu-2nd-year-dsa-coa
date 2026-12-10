/*
 * 23 - Indexed Sequential Search
 * --------------------------------
 * What is this?  A middle ground between linear search (file 22)
 * and binary search (file 24). The sorted array is divided into
 * BLOCKS, and a small INDEX table remembers the largest key in
 * each block. Search in two steps: (1) use the index to find the
 * right block, (2) linear-search inside that one block only.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 3 (Searching).
 * It is how real systems search large files: an index narrows
 * the search, then a short sequential scan finishes it.
 * How it works: with block size 3 and 12 elements, the index has
 * 4 entries (the last key of each block). To find a key, walk the
 * tiny index until the block whose max key >= the key, then scan
 * just those 3 elements.
 *
 * Time complexity: about O(n / block + block) -- much better than
 * O(n) linear search when the index is small, but it needs the
 * array sorted and extra space for the index.
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

#define N 12
#define BLOCK 3   /* elements per block */

/* Search for `key` in sorted array `arr`.
   Returns the index, or -1 if absent. `comparisons` counts checks. */
int indexed_sequential_search(int arr[], int n, int key, int *comparisons) {
    /* The index: the largest key in each block. */
    int index[4];               /* N / BLOCK = 4 blocks */
    int num_blocks = n / BLOCK;
    int b, i, start, end;
    *comparisons = 0;

    /* Step 0: build the index (one entry per block). */
    for (b = 0; b < num_blocks; b++) {
        index[b] = arr[(b + 1) * BLOCK - 1];   /* last element of block b */
    }
    printf("   Index (max key of each block): [ ");
    for (b = 0; b < num_blocks; b++) {
        printf("%d ", index[b]);
    }
    printf("]\n");

    /* Step 1: find the block that could contain the key -- the first
       block whose max key is >= the key. */
    b = 0;
    while (b < num_blocks) {
        (*comparisons)++;
        if (key <= index[b]) {
            break;
        }
        b++;
    }
    if (b == num_blocks) {
        printf("   Key %d is larger than every block's max -- absent.\n", key);
        return -1;
    }
    printf("   Key %d belongs to block %d (elements %d..%d).\n",
           key, b, b * BLOCK, (b + 1) * BLOCK - 1);

    /* Step 2: linear search inside that one block only. */
    start = b * BLOCK;
    end = (b + 1) * BLOCK - 1;
    for (i = start; i <= end; i++) {
        (*comparisons)++;
        if (arr[i] == key) {
            return i;
        }
        if (arr[i] > key) {
            break;   /* sorted: no point looking further in this block */
        }
    }
    return -1;
}

int main(void) {
    /* A SORTED array -- this method needs sorted data. */
    int arr[N] = {2, 5, 8, 12, 17, 23, 31, 38, 44, 50, 57, 63};
    int key, index, comparisons, i;

    printf("=== 23 - Indexed Sequential Search (Unit 3) ===\n\n");
    printf("Sorted array: [ ");
    for (i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("]  (block size %d, %d blocks)\n\n", BLOCK, N / BLOCK);

    key = 23;
    printf("Search %d:\n", key);
    index = indexed_sequential_search(arr, N, key, &comparisons);
    printf("   -> found at index %d after %d comparison(s).\n\n", index, comparisons);

    key = 50;
    printf("Search %d:\n", key);
    index = indexed_sequential_search(arr, N, key, &comparisons);
    printf("   -> found at index %d after %d comparison(s).\n\n", index, comparisons);

    key = 99;
    printf("Search %d:\n", key);
    index = indexed_sequential_search(arr, N, key, &comparisons);
    printf("   -> not found (index %d) after %d comparison(s).\n\n", index, comparisons);

    printf("Compare with file 22: linear search would check up to 12\n"
           "elements. Here the index skips whole blocks, so only a\n"
           "few comparisons are needed -- at the cost of a sorted\n"
           "array and a small index table.\n");
    return 0;
}
