/* ============================================================================
 * 20_memory_hierarchy_amat.c  |  AKTU COA (KCS-302/BCS-302) - Unit 4
 * WHAT:  Calculates AMAT - Average Memory Access Time - for a memory
 *        hierarchy with L1 cache, L2 cache and main memory.
 * WHY IT MATTERS: AMAT is THE formula of Unit 4: AMAT = hit time + miss
 *        rate x miss penalty. Exams give you hit rates and access times
 *        and ask for AMAT, or ask how much a better cache helps.
 * HOW IT WORKS: Start at L1. On a miss you pay L1's time plus the time
 *        to go to L2; on an L2 miss you also pay the main-memory time.
 *        We work it out step by step, then show what happens if the L1
 *        hit rate improves - the same numbers, a better answer.
 * ========================================================================== */
#include <stdio.h>

/* AMAT for a 2-level cache: L1 hit time + L1 miss rate x (L2 time + L2 miss rate x memory time). */
double amat(double l1_time, double l1_miss, double l2_time, double l2_miss, double mem_time) {
    double l2_amat = l2_time + l2_miss * mem_time;   /* time once you reach L2 */
    return l1_time + l1_miss * l2_amat;              /* time from the CPU's view */
}

int main(void) {
    double l1_time = 1;      /* 1 cycle to hit in L1 */
    double l2_time = 10;     /* 10 cycles to hit in L2 */
    double mem_time = 100;   /* 100 cycles to fetch from main memory */
    double l1_hit = 0.90, l2_hit = 0.80;   /* hit rates */
    double l1_miss = 1 - l1_hit, l2_miss = 1 - l2_hit;

    printf("=== Average Memory Access Time - AMAT (Unit 4) ===\n\n");
    printf("L1: hit time %g cycle,  hit rate %.0f%% (miss rate %.0f%%)\n",
           l1_time, l1_hit * 100, l1_miss * 100);
    printf("L2: hit time %g cycles, hit rate %.0f%% (miss rate %.0f%%)\n",
           l2_time, l2_hit * 100, l2_miss * 100);
    printf("Main memory: %g cycles\n\n", mem_time);

    double l2_amat = l2_time + l2_miss * mem_time;
    printf("Step 1 - time once you reach L2:\n");
    printf("  L2 AMAT = %g + %.2f x %g = %.2f cycles\n", l2_time, l2_miss, mem_time, l2_amat);
    double total = amat(l1_time, l1_miss, l2_time, l2_miss, mem_time);
    printf("Step 2 - time from the CPU (AMAT):\n");
    printf("  AMAT = %g + %.2f x %.2f = %.2f cycles per access\n\n", l1_time, l1_miss, l2_amat, total);
    printf("So an average memory access costs %.2f cycles, not 1 - the\n", total);
    printf("10%% of accesses that miss L1 drag the average up.\n\n");

    /* What if the L1 hit rate improves from 90% to 95%? */
    double better = amat(l1_time, 0.05, l2_time, l2_miss, mem_time);
    printf("If L1 hit rate improves to 95%% (miss rate 5%%):\n");
    printf("  AMAT = %.2f cycles  (was %.2f) - a %.1f%% improvement.\n",
           better, total, 100.0 * (total - better) / total);
    printf("A small hit-rate gain saves a lot, because a miss is so costly.\n");
    return 0;
}
