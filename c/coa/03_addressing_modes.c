/* ============================================================================
 * 03_addressing_modes.c  |  AKTU COA (KCS-302/BCS-302) - Unit 1
 * WHAT:  Simulates the 7 addressing modes - the different ways an
 *        instruction can find its operand (the data it works on).
 * WHY IT MATTERS: Every instruction uses an addressing mode, and exams ask
 *        you to find the effective address for each mode. This shows all 7
 *        on the same small memory so you can compare them.
 * HOW IT WORKS: A tiny memory of 16 cells and 4 registers. Each mode is a
 *        small function that computes the effective address (EA) and loads
 *        the value from there. Register R1 = 3 is the index register,
 *        PC = 10 is used for the relative mode.
 * ========================================================================== */
#include <stdio.h>

#define MEM_SIZE 16
int memory[MEM_SIZE];   /* our tiny main memory */
int reg[4];             /* R0..R3, general purpose registers */
int pc = 10;            /* program counter, used by relative addressing */

/* Fill memory with easy numbers: memory[i] = 10 * i, so address = value/10. */
void init_memory(void) {
    int i;
    for (i = 0; i < MEM_SIZE; i++) memory[i] = 10 * i;
    reg[0] = 0; reg[1] = 3; reg[2] = 5; reg[3] = 7;
    memory[3] = 99;   /* a special value at address 3, for indirect mode */
    memory[8] = 77;   /* a special value at address 8, for indexed mode  */
}

int main(void) {
    int ea, value;
    init_memory();

    printf("=== Addressing Modes (Unit 1) ===\n");
    printf("Memory: address i holds 10*i (except mem[3]=99, mem[8]=77)\n");
    printf("Registers: R0=0 R1=3 R2=5 R3=7, PC=10\n\n");

    /* 1. Immediate: the operand IS the number in the instruction. No memory. */
    value = 42;
    printf("1. Immediate   : operand is the value itself      -> %d\n", value);

    /* 2. Direct: the instruction gives the address, value lives there. */
    ea = 5; value = memory[ea];
    printf("2. Direct      : EA = 5                           -> mem[5] = %d\n", value);

    /* 3. Indirect: the instruction gives an address that HOLDS the address. */
    memory[2] = 3;           /* cell 2 holds a pointer: the address 3 */
    ea = memory[2]; value = memory[ea];
    printf("3. Indirect    : EA = mem[2] = %d                 -> mem[%d] = %d\n", ea, ea, value);

    /* 4. Register: the operand is already in a register. No memory at all. */
    value = reg[2];
    printf("4. Register    : operand is in R2                 -> %d\n", value);

    /* 5. Register-indirect: a register holds the address. */
    ea = reg[1]; value = memory[ea];
    printf("5. Reg-indirect: EA = R1 = %d                     -> mem[%d] = %d\n", ea, ea, value);

    /* 6. Indexed: address = base address + index register. */
    ea = 5 + reg[1]; value = memory[ea];
    printf("6. Indexed     : EA = 5 + R1 = 5 + 3 = %d          -> mem[%d] = %d\n", ea, ea, value);

    /* 7. Relative: address = PC + offset (used for jumps/branches). */
    ea = pc + (-2); value = memory[ea];
    printf("7. Relative    : EA = PC + (-2) = 10 - 2 = %d      -> mem[%d] = %d\n", ea, ea, value);

    printf("\nSame data, different paths: direct/indirect/indexed can all\n");
    printf("reach a value - the mode only changes HOW the address is found.\n");
    return 0;
}
