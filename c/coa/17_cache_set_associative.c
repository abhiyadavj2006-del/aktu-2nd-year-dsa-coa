/* ============================================================================
 * 17_cache_set_associative.c  |  AKTU COA (KCS-302/BCS-302) - Unit 4
 * WHAT:  Simulates a 2-way set-associative cache - the middle ground
 *        between direct-mapped (file 15) and fully associative (file 16).
 * WHY IT MATTERS: This is the design real CPUs actually use. A block can
 *        go in either of 2 lines in its set, so most conflict misses go
 *        away but the search is still small. Exams love this one.
 * HOW IT WORKS: 4 lines = 2 sets of 2 lines each. Set = block % 2, and
 *        tag = block / 2. On each access we search only the 2 lines of
 *        that set. A miss loads into an empty line of the set, else it
 *        replaces the first line of the set.
 * ========================================================================== */
#include <stdio.h>

#define SETS 2
#define WAYS 2        /* 2-way: 2 lines per set */
#define BLOCK_SIZE 4

int main(void) {
    /* Same trace as files 15 and 16, so all three can be compared. */
    int trace[] = {0, 4, 8, 0, 4, 16, 0, 8, 20, 4};
    int n = sizeof(trace) / sizeof(trace[0]);
    int tag[SETS][WAYS];    /* tag stored in each line of each set */
    int valid[SETS][WAYS];
    int hits = 0, misses = 0, i, w;

    for (i = 0; i < SETS; i++)
        for (w = 0; w < WAYS; w++) { tag[i][w] = -1; valid[i][w] = 0; }

    printf("=== 2-Way Set-Associative Cache (Unit 4) ===\n");
    printf("Cache: %d sets x %d ways = 4 lines, block size %d bytes.\n", SETS, WAYS, BLOCK_SIZE);
    printf("Set = block %% %d, tag = block / %d. A block can use either\n", SETS, SETS);
    printf("line of its set - so two blocks in one set can live together.\n\n");
    printf("Addr | Block | Set | Tag | Result\n");
    printf("-----+-------+-----+-----+--------\n");
    for (i = 0; i < n; i++) {
        int addr = trace[i];
        int block = addr / BLOCK_SIZE;
        int set = block % SETS;
        int t = block / SETS;
        int hit = 0, empty = -1;
        /* Search only the 2 lines of this set. */
        for (w = 0; w < WAYS; w++) {
            if (valid[set][w] && tag[set][w] == t) hit = 1;
            if (!valid[set][w] && empty == -1) empty = w;
        }
        if (hit) { hits++; }
        else {
            misses++;
            int where = (empty != -1) ? empty : 0;  /* else replace way 0 */
            tag[set][where] = t; valid[set][where] = 1;
        }
        printf("%4d | %5d | %3d | %3d | %s\n", addr, block, set, t, hit ? "HIT" : "MISS");
    }
    printf("\nHits = %d, Misses = %d, Hit rate = %.1f%%\n",
           hits, misses, 100.0 * hits / n);
    printf("Three designs on the same trace:\n");
    printf("  direct-mapped (15): conflict misses when two blocks share a line\n");
    printf("  fully assoc.  (16): no conflict misses, searches all lines\n");
    printf("  2-way set-assoc   : most conflicts gone, searches only 2 lines\n");
    printf("That is why real CPUs use set-associative caches.\n");
    return 0;
}
