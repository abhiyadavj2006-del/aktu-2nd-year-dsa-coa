/* ============================================================================
 * 12_instruction_cycle_fetch_execute.c  |  AKTU COA (KCS-302/BCS-302) - Unit 3
 * WHAT:  Simulates the fetch-decode-execute cycle - the heartbeat of every
 *        CPU - for a tiny instruction set: LOAD, ADD, STORE, HALT.
 * WHY IT MATTERS: The instruction cycle is the core of Unit 3. Exams ask
 *        you to trace a program through fetch, decode and execute, and to
 *        say what PC, MAR, MDR and IR hold at each step.
 * HOW IT WORKS: A small memory holds a 4-instruction program. The CPU
 *        repeats: FETCH the instruction at PC, DECODE it into opcode +
 *        address, EXECUTE it (LOAD/ADD/STORE change the accumulator).
 *        Each step is printed, so you can follow the registers.
 * ========================================================================== */
#include <stdio.h>

#define MEM_SIZE 16
/* Our tiny instruction set: the opcode is the top digit, address the rest. */
#define OP_LOAD  1   /* LOAD addr : ACC = memory[addr] */
#define OP_ADD   2   /* ADD  addr : ACC = ACC + memory[addr] */
#define OP_STORE 3   /* STORE addr: memory[addr] = ACC */
#define OP_HALT  0   /* HALT : stop */

int memory[MEM_SIZE];
int ACC = 0;   /* accumulator - the CPU's working register */
int PC = 0;    /* program counter - address of the next instruction */
int IR = 0;    /* instruction register - holds the fetched instruction */

const char *op_name(int op) {
    switch (op) {
        case OP_LOAD: return "LOAD";
        case OP_ADD: return "ADD";
        case OP_STORE: return "STORE";
        case OP_HALT: return "HALT";
        default: return "???";
    }
}

int main(void) {
    int i, cycle = 1;
    for (i = 0; i < MEM_SIZE; i++) memory[i] = 0;
    /* The program (addresses 0-3), written as opcode*100 + address: */
    memory[0] = 110;   /* LOAD 10  : ACC = mem[10] */
    memory[1] = 211;   /* ADD  11  : ACC = ACC + mem[11] */
    memory[2] = 312;   /* STORE 12 : mem[12] = ACC */
    memory[3] = 0;     /* HALT */
    memory[10] = 20;   /* data */
    memory[11] = 22;   /* data */

    printf("=== Fetch-Decode-Execute Cycle (Unit 3) ===\n\n");
    printf("Program: LOAD 10, ADD 11, STORE 12, HALT\n");
    printf("Data: mem[10] = 20, mem[11] = 22\n\n");

    while (1) {
        /* ---- FETCH: get the instruction at PC into IR, then move PC on. */
        IR = memory[PC];
        printf("Cycle %d - FETCH:   IR <- mem[%d] = %d,  PC <- %d\n",
               cycle, PC, IR, PC + 1);
        PC = PC + 1;
        /* ---- DECODE: split the instruction into opcode and address. */
        int opcode = IR / 100;
        int address = IR % 100;
        printf("         DECODE:  opcode %d (%s), address %d\n",
               opcode, op_name(opcode), address);
        /* ---- EXECUTE: do what the opcode says. */
        if (opcode == OP_HALT) {
            printf("         EXECUTE: HALT - stop.\n");
            break;
        } else if (opcode == OP_LOAD) {
            ACC = memory[address];
            printf("         EXECUTE: ACC <- mem[%d] = %d\n", address, ACC);
        } else if (opcode == OP_ADD) {
            ACC = ACC + memory[address];
            printf("         EXECUTE: ACC <- ACC + mem[%d] = %d\n", address, ACC);
        } else if (opcode == OP_STORE) {
            memory[address] = ACC;
            printf("         EXECUTE: mem[%d] <- ACC = %d\n", address, ACC);
        } else {
            printf("         EXECUTE: unknown opcode - stop.\n");
            break;
        }
        printf("\n");
        cycle++;
        if (cycle > 10) { printf("Too many cycles - stopping.\n"); break; }
    }
    printf("\nFinal: ACC = %d, mem[12] = %d (20 + 22 = 42 - correct!)\n", ACC, memory[12]);
    return 0;
}
