/* ============================================================================
 * 21_programmed_io_interrupt_io.c  |  AKTU COA (KCS-302/BCS-302) - Unit 5
 * WHAT:  Simulates transferring 10 bytes from a slow device two ways:
 *        programmed I/O (the CPU keeps asking "are you ready?") and
 *        interrupt-initiated I/O (the CPU works, the device taps it when
 *        ready). We count the CPU cycles each method wastes.
 * WHY IT MATTERS: This is the classic Unit 5 comparison. Exams ask why
 *        interrupts beat polling, and by how much. The answer is the
 *        wasted cycles - this counts them.
 * HOW IT WORKS: The device needs 50 cycles to prepare each byte. In
 *        programmed I/O the CPU polls (asks) every cycle until the byte
 *        is ready - all 50 cycles per byte are wasted. With interrupts
 *        the CPU does useful work and only spends 5 cycles per byte
 *        handling the interrupt. Same 10 bytes, very different cost.
 * ========================================================================== */
#include <stdio.h>

#define BYTES 10
#define DEVICE_READY_AFTER 50   /* cycles the device needs per byte */
#define INTERRUPT_COST 5       /* cycles to handle one interrupt */
#define POLL_COST 1            /* cycles per poll (asking "ready yet?") */

int main(void) {
    int i, cpu_cycles, useful_cycles;

    printf("=== Programmed I/O vs Interrupt-Initiated I/O (Unit 5) ===\n");
    printf("Transfer %d bytes. Device needs %d cycles to prepare each byte.\n\n",
           BYTES, DEVICE_READY_AFTER);

    /* ---- Programmed I/O (polling): CPU waits, asking again and again. */
    cpu_cycles = 0; useful_cycles = 0;
    for (i = 0; i < BYTES; i++) {
        int waited = 0;
        while (waited < DEVICE_READY_AFTER) {
            waited++; cpu_cycles += POLL_COST;   /* one poll per cycle, wasted */
        }
        cpu_cycles += 2;   /* 2 cycles to actually read the byte */
    }
    printf("Programmed I/O (polling):\n");
    printf("  CPU cycles used   = %d  (%d bytes x %d wait + 2 per read)\n",
           cpu_cycles, BYTES, DEVICE_READY_AFTER);
    printf("  Useful work done  = %d cycles (the CPU just waited)\n", useful_cycles);
    printf("  Wasted cycles     = %d (%.0f%% of the CPU's time!)\n\n",
           cpu_cycles - 2 * BYTES, 100.0 * (cpu_cycles - 2 * BYTES) / cpu_cycles);
    int programmed_cycles = cpu_cycles;

    /* ---- Interrupt I/O: CPU works, device interrupts when a byte is ready. */
    cpu_cycles = 0; useful_cycles = 0;
    for (i = 0; i < BYTES; i++) {
        useful_cycles += DEVICE_READY_AFTER;   /* CPU does real work meanwhile */
        cpu_cycles += INTERRUPT_COST + 2;     /* interrupt + read the byte */
    }
    printf("Interrupt-initiated I/O:\n");
    printf("  CPU cycles used   = %d  (%d bytes x %d interrupt + 2 per read)\n",
           cpu_cycles, BYTES, INTERRUPT_COST);
    printf("  Useful work done  = %d cycles (while the device was busy)\n", useful_cycles);
    printf("  Wasted cycles     = 0\n\n");
    printf("Comparison: programmed I/O costs %d CPU cycles, interrupts cost\n", programmed_cycles);
    printf("%d - interrupts are %.1fx cheaper, and the CPU gets %d cycles\n",
           cpu_cycles, (double)programmed_cycles / cpu_cycles, useful_cycles);
    printf("of useful work done for free. That is why slow devices use interrupts.\n");
    return 0;
}
