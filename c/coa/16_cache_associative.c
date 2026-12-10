/* ============================================================================
 * 16_cache_associative.c  |  AKTU COA (KCS-302/BCS-302) - Unit 4
 * WHAT:  Simulates a fully associative cache - any memory block can live
 *        in ANY cache line. We run the same address trace as file 15 so
 *        you can compare the two designs directly.
 * WHY IT MATTERS: Fully associative mapping removes conflict misses
 *        completely - the price is that every line must be searched at
 *        once. Exams ask you to compare the three mappings (direct,
 *        associative, set-associative) on the same trace.
 * HOW IT WORKS: Cache has 4 lines and no index at all - the whole block
 *        number IS the tag. On each access we search all 4 lines for the
 *        tag. A miss loads the block into any empty line (or, when full,
 *        replaces line 0 - a simple policy; file 18 studies policies).
 * ========================================================================== */
#include <stdio.h>

#define CACHE_LINES 4
#define BLOCK_SIZE 4

int main(void) {
    /* Same trace as file 15, so the results are directly comparable. */
    int trace[] = {0, 4, 8, 0, 4, 16, 0, 8, 20, 4};
    int n = sizeof(trace) / sizeof(trace[0]);
    int tag[CACHE_LINES];    /* the block number stored in each line */
    int valid[CACHE_LINES];
    int hits = 0, misses = 0, i, j;

    for (i = 0; i < CACHE_LINES; i++) { tag[i] = -1; valid[i] = 0; }

    printf("=== Fully Associative Cache (Unit 4) ===\n");
    printf("Cache: %d lines, block size %d bytes. No index - any block\n", CACHE_LINES, BLOCK_SIZE);
    printf("can go in any line, so the whole block number is the tag.\n\n");
    printf("Addr | Block | Result | Cache tags after access\n");
    printf("-----+-------+--------+------------------------\n");
    for (i = 0; i < n; i++) {
        int addr = trace[i];
        int block = addr / BLOCK_SIZE;
        int hit = 0, empty = -1;
        /* Search EVERY line for the tag - in hardware this is parallel. */
        for (j = 0; j < CACHE_LINES; j++) {
            if (valid[j] && tag[j] == block) hit = 1;
            if (!valid[j] && empty == -1) empty = j;
        }
        if (hit) { hits++; }
        else {
            misses++;
            /* Load into an empty line if there is one, else replace line 0. */
            int where = (empty != -1) ? empty : 0;
            tag[where] = block; valid[where] = 1;
        }
        printf("%4d | %5d | %s  | [", addr, block, hit ? "HIT " : "MISS");
        for (j = 0; j < CACHE_LINES; j++)
            printf("%s%d", j ? ", " : "", valid[j] ? tag[j] : -1);
        printf("]\n");
    }
    printf("\nHits = %d, Misses = %d, Hit rate = %.1f%%\n",
           hits, misses, 100.0 * hits / n);
    printf("Compare with file 15 (direct-mapped) on the same trace:\n");
    printf("associative has NO conflict misses - 0 and 16 can live together.\n");
    printf("The cost: searching all lines at once needs extra hardware.\n");
    return 0;
}
