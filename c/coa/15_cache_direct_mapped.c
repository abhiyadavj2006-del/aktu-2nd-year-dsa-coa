/* ============================================================================
 * 15_cache_direct_mapped.c  |  AKTU COA (KCS-302/BCS-302) - Unit 4
 * WHAT:  Simulates a direct-mapped cache - the simplest cache. Each memory
 *        block can live in exactly ONE cache line. We run an address trace
 *        and count hits and misses.
 * WHY IT MATTERS: Cache mapping is the heart of Unit 4. Exams ask you to
 *        split an address into tag / index / offset and to find hit or
 *        miss for each address in a trace. This does exactly that.
 * HOW IT WORKS: Cache has 4 lines, block size 4 bytes (offset = 2 bits,
 *        index = 2 bits, tag = the rest). For each address: index = which
 *        line, tag = the label stored in that line. Same tag = HIT, else
 *        MISS (and the new tag replaces the old one - that is a conflict).
 * ========================================================================== */
#include <stdio.h>

#define CACHE_LINES 4
#define BLOCK_SIZE 4   /* 4 bytes per block, so offset is 2 bits */

int main(void) {
    /* Address trace (byte addresses). 0,4,8,... are block starts. */
    int trace[] = {0, 4, 8, 0, 4, 16, 0, 8, 20, 4};
    int n = sizeof(trace) / sizeof(trace[0]);
    int tag[CACHE_LINES];    /* the tag stored in each cache line */
    int valid[CACHE_LINES];  /* 1 if the line holds a real block, else 0 */
    int hits = 0, misses = 0, i;

    for (i = 0; i < CACHE_LINES; i++) { tag[i] = -1; valid[i] = 0; }

    printf("=== Direct-Mapped Cache (Unit 4) ===\n");
    printf("Cache: %d lines, block size %d bytes.\n", CACHE_LINES, BLOCK_SIZE);
    printf("Address split: block = addr / 4, index = block %% 4, tag = block / 4.\n\n");
    printf("Addr | Block | Index | Tag | Result\n");
    printf("-----+-------+-------+-----+--------\n");
    for (i = 0; i < n; i++) {
        int addr = trace[i];
        int block = addr / BLOCK_SIZE;
        int index = block % CACHE_LINES;
        int t = block / CACHE_LINES;
        const char *result;
        if (valid[index] && tag[index] == t) {
            hits++; result = "HIT";
        } else {
            misses++; result = "MISS";
            tag[index] = t; valid[index] = 1;   /* load the block into the line */
        }
        printf("%4d | %5d | %5d | %3d | %s\n", addr, block, index, t, result);
    }
    printf("\nHits = %d, Misses = %d, Hit rate = %.1f%%\n",
           hits, misses, 100.0 * hits / n);
    printf("Note: address 0 and 16 fight for line 0 (both have index 0,\n");
    printf("different tags) - that is a CONFLICT miss, the weakness of\n");
    printf("direct-mapped caches. Files 16-17 show the fixes.\n");
    return 0;
}
