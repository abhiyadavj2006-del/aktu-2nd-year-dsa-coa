/* ============================================================================
 * 04_register_bus_transfer.c  |  AKTU COA (KCS-302/BCS-302) - Unit 1
 * WHAT:  Simulates register transfer (R1 <- R2) and bus transfer - how data
 *        moves between registers and memory over a shared bus.
 * WHY IT MATTERS: The CPU is just registers + a bus + memory. Every
 *        instruction is a set of transfers like these; exams ask you to
 *        write the micro-operations (e.g. "MAR <- PC", "MDR <- M[MAR]").
 * HOW IT WORKS: 4 registers, a small memory, and one shared bus. Only one
 *        register may put data on the bus at a time (that is the whole point
 *        of a bus). Each transfer is printed step by step.
 * ========================================================================== */
#include <stdio.h>

#define MEM_SIZE 8
int reg[4];              /* R0..R3 */
int memory[MEM_SIZE];    /* small main memory */
int bus;                 /* the single shared bus - one value at a time */
int MAR, MDR, PC, IR;    /* special registers: address, data, counter, instruction */

/* Put a register's value onto the bus, then load it into another register. */
void transfer(int src, int dst) {
    bus = reg[src];              /* source drives the bus */
    reg[dst] = bus;              /* destination reads the bus */
    printf("  R%d -> bus (%d) -> R%d   | R = [%d, %d, %d, %d]\n",
           src, bus, dst, reg[0], reg[1], reg[2], reg[3]);
}

int main(void) {
    int i;
    printf("=== Register and Bus Transfer (Unit 1) ===\n\n");
    for (i = 0; i < MEM_SIZE; i++) memory[i] = 100 + 10 * i;
    reg[0] = 10; reg[1] = 20; reg[2] = 30; reg[3] = 0;

    printf("Start:  R = [%d, %d, %d, %d]\n", reg[0], reg[1], reg[2], reg[3]);
    printf("Memory: mem[0..7] = 100, 110, 120, ... 170\n\n");

    printf("1. Register transfer R3 <- R1 (micro-op: R3 <- R1):\n");
    transfer(1, 3);

    printf("\n2. Register transfer R0 <- R2:\n");
    transfer(2, 0);

    printf("\n3. Memory read - fetch mem[4] into R1, step by step:\n");
    MAR = 4;                    /* MAR <- 4 : put the address in MAR */
    printf("   MAR <- 4        (address register holds 4)\n");
    MDR = memory[MAR];          /* MDR <- M[MAR] : memory puts value on bus */
    printf("   MDR <- M[MAR]   (memory[4] = %d lands in MDR)\n", MDR);
    bus = MDR; reg[1] = bus;    /* R1 <- MDR */
    printf("   R1 <- MDR       (R1 is now %d)\n", reg[1]);

    printf("\n4. Memory write - store R0 into mem[2], step by step:\n");
    MAR = 2; MDR = reg[0];
    printf("   MAR <- 2, MDR <- R0 (%d)\n", MDR);
    memory[MAR] = MDR;          /* M[MAR] <- MDR */
    printf("   M[MAR] <- MDR   (memory[2] is now %d)\n", memory[2]);

    printf("\n5. Fetch an instruction (PC points at the next instruction):\n");
    PC = 0;
    MAR = PC; MDR = memory[MAR]; IR = MDR; PC = PC + 1;
    printf("   MAR <- PC(0), MDR <- M[0] = %d, IR <- MDR, PC <- PC+1 = %d\n", IR, PC);
    printf("   (IR now holds the instruction to execute.)\n");

    printf("\nFinal: R = [%d, %d, %d, %d], mem[2] = %d\n",
           reg[0], reg[1], reg[2], reg[3], memory[2]);
    printf("Key idea: the bus carries ONE value at a time, so transfers\n");
    printf("happen one after another - that is why a CPU needs many cycles.\n");
    return 0;
}
