/* ============================================================================
 * 22_dma_transfer.c  |  AKTU COA (KCS-302/BCS-302) - Unit 5
 * WHAT:  Simulates DMA (Direct Memory Access) - a DMA controller moves a
 *        block of data between a device and memory WITHOUT the CPU, in
 *        two modes: cycle stealing and burst mode.
 * WHY IT MATTERS: DMA is the fastest transfer mode in Unit 5. Exams ask
 *        you to compare cycle stealing with burst mode and to explain why
 *        the CPU is still slowed down a little even with DMA.
 * HOW IT WORKS: 100 bytes must move. Each byte takes 1 bus cycle.
 *        Cycle stealing: the DMA takes 1 bus cycle, then gives the bus
 *        back to the CPU for 3 cycles, then takes 1 again - the CPU is
 *        slowed, but never stopped for long. Burst mode: the DMA takes
 *        the bus for all 100 bytes at once - fastest transfer, but the
 *        CPU is completely blocked for 100 cycles.
 * ========================================================================== */
#include <stdio.h>

#define TOTAL_BYTES 100
#define STEAL_EVERY 4   /* cycle stealing: DMA takes 1 cycle out of every 4 */

int main(void) {
    int bytes_moved = 0, cpu_cycles = 0, dma_cycles = 0, total_cycles = 0;
    int cpu_work = 0;

    printf("=== DMA Transfer: Cycle Stealing vs Burst Mode (Unit 5) ===\n");
    printf("Move %d bytes. Each byte costs 1 bus cycle.\n\n", TOTAL_BYTES);

    /* ---- Cycle stealing: DMA grabs 1 cycle, CPU gets the next 3. */
    bytes_moved = 0; cpu_cycles = 0; dma_cycles = 0; cpu_work = 0;
    while (bytes_moved < TOTAL_BYTES) {
        dma_cycles++; bytes_moved++;              /* DMA steals 1 cycle */
        int cpu_slots = 3;                        /* then CPU gets 3 cycles */
        while (cpu_slots > 0 && bytes_moved < TOTAL_BYTES) {
            cpu_cycles++; cpu_work++; cpu_slots--;
        }
        /* Note: the CPU also runs during the last 3 cycles after the final byte. */
    }
    /* The loop above ends right after the last DMA byte; add the final CPU slots. */
    cpu_cycles += 3; cpu_work += 3;
    total_cycles = dma_cycles + cpu_cycles;
    int steal_total = total_cycles;   /* remember this before burst mode reuses the variables */
    printf("Cycle stealing (DMA takes 1 cycle in %d):\n", STEAL_EVERY);
    printf("  Transfer finished in %d bus cycles (%d DMA + %d CPU)\n",
           total_cycles, dma_cycles, cpu_cycles);
    printf("  CPU did %d cycles of useful work during the transfer.\n", cpu_work);
    printf("  CPU slowdown: it waited only 1 cycle at a time - never blocked long.\n\n");

    /* ---- Burst mode: DMA takes the bus for the whole block, CPU waits. */
    dma_cycles = TOTAL_BYTES;   /* all 100 bytes, back to back */
    cpu_cycles = 0;             /* CPU gets nothing until the burst ends */
    total_cycles = dma_cycles;
    printf("Burst mode (DMA takes the bus for the whole block):\n");
    printf("  Transfer finished in %d bus cycles (all DMA)\n", total_cycles);
    printf("  CPU did 0 cycles of useful work - blocked for all %d cycles.\n", TOTAL_BYTES);
    printf("  Then the CPU resumes, having waited the full burst.\n\n");

    printf("Comparison:\n");
    printf("  Burst is faster for the transfer itself (%d vs %d cycles),\n",
           TOTAL_BYTES, steal_total);
    printf("  but cycle stealing keeps the CPU working (only 1-in-%d cycles\n", STEAL_EVERY);
    printf("  stolen). Use burst for big blocks, cycle stealing when the\n");
    printf("  CPU must stay responsive.\n");
    return 0;
}
