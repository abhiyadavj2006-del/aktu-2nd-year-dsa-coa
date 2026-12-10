/* ============================================================================
 * 18_cache_replacement_policies.c  |  AKTU COA (KCS-302/BCS-302) - Unit 4
 * WHAT:  Runs the SAME address trace through a 4-line fully associative
 *        cache twice - once with LRU replacement, once with FIFO - and
 *        compares the hit rates.
 * WHY IT MATTERS: When a cache is full, SOMETHING must be thrown out.
 *        LRU (throw out the Least Recently Used) and FIFO (throw out the
 *        oldest) are the two policies exams ask you to compare.
 * HOW IT WORKS: We keep a counter (a clock) that ticks on every access.
 *        LRU stamps each line with the time it was last used and evicts
 *        the oldest stamp. FIFO stamps each line with the time it was
 *        LOADED and evicts the oldest load - hits do not change the stamp.
 *        That one difference is the whole story.
 * ========================================================================== */
#include <stdio.h>

#define CACHE_LINES 4
#define BLOCK_SIZE 4

/* Run one trace through a 4-line cache with the given policy.
 * policy: 0 = LRU (stamp on every use), 1 = FIFO (stamp only on load). */
int run_trace(const int *trace, int n, int policy, const char *name) {
    int tag[CACHE_LINES];
    int valid[CACHE_LINES];
    int stamp[CACHE_LINES];   /* LRU: last-use time; FIFO: load time */
    int clock = 0, hits = 0, misses = 0, i, j;
    for (i = 0; i < CACHE_LINES; i++) { tag[i] = -1; valid[i] = 0; stamp[i] = 0; }

    printf("--- %s ---\n", name);
    for (i = 0; i < n; i++) {
        int block = trace[i] / BLOCK_SIZE;
        int hit_at = -1, empty = -1;
        clock++;
        for (j = 0; j < CACHE_LINES; j++) {
            if (valid[j] && tag[j] == block) hit_at = j;
            if (!valid[j] && empty == -1) empty = j;
        }
        if (hit_at != -1) {
            hits++;
            if (policy == 0) stamp[hit_at] = clock;  /* LRU: a hit refreshes the stamp */
            printf("addr %2d (block %d): HIT\n", trace[i], block);
        } else {
            misses++;
            int where;
            if (empty != -1) where = empty;          /* free line: just use it */
            else {
                /* Cache full: evict the line with the OLDEST stamp. */
                where = 0;
                for (j = 1; j < CACHE_LINES; j++)
                    if (stamp[j] < stamp[where]) where = j;
                printf("addr %2d (block %d): MISS, evict block %d from line %d\n",
                       trace[i], block, tag[where], where);
            }
            tag[where] = block; valid[where] = 1; stamp[where] = clock;
            if (empty != -1)
                printf("addr %2d (block %d): MISS, load into empty line %d\n",
                       trace[i], block, where);
        }
    }
    printf("Result: hits = %d, misses = %d, hit rate = %.1f%%\n\n",
           hits, misses, 100.0 * hits / n);
    return hits;
}

int main(void) {
    /* A trace with a repeating pattern, so reuse matters. */
    int trace[] = {0, 4, 8, 12, 0, 4, 16, 0, 4, 8, 12, 16};
    int n = sizeof(trace) / sizeof(trace[0]);
    int lru_hits, fifo_hits;

    printf("=== Cache Replacement: LRU vs FIFO (Unit 4) ===\n");
    printf("Cache: 4 lines, fully associative, block size 4 bytes.\n");
    printf("Trace: 0 4 8 12 0 4 16 0 4 8 12 16\n\n");
    lru_hits = run_trace(trace, n, 0, "LRU  (evict Least Recently Used)");
    fifo_hits = run_trace(trace, n, 1, "FIFO (evict the oldest loaded)");
    printf("Summary: LRU %d hits, FIFO %d hits (out of %d accesses).\n", lru_hits, fifo_hits, n);
    printf("LRU usually wins because it keeps blocks that are USED often,\n");
    printf("while FIFO can throw out a block that is still being used a lot.\n");
    printf("FIFO is cheaper in hardware - just a counter, no use-tracking.\n");
    return 0;
}
