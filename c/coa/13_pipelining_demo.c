/* ============================================================================
 * 13_pipelining_demo.c  |  AKTU COA (KCS-302/BCS-302) - Unit 3
 * WHAT:  Simulates a 5-stage pipeline (IF, ID, EX, MEM, WB) for 5
 *        instructions, showing how a data hazard forces a stall (a bubble).
 * WHY IT MATTERS: Pipelining is how CPUs run one instruction per cycle.
 *        Exams ask you to draw the pipeline timing diagram and to spot
 *        hazards - this prints exactly that diagram.
 * HOW IT WORKS: Each instruction moves one stage per cycle, like cars on
 *        an assembly line. Instruction 2 needs the result of instruction
 *        1, which is not ready yet - so the pipeline stalls for 1 cycle
 *        (a bubble, shown as "--"). We count cycles with and without it.
 * ========================================================================== */
#include <stdio.h>

#define STAGES 5
#define NINSTR 5
/* The 5 pipeline stages, in order. */
const char *stage_name[STAGES] = {"IF", "ID", "EX", "MEM", "WB"};
/* Our 5 instructions: I2 depends on I1's result (a data hazard). */
const char *instr[NINSTR] = {
    "I1: LOAD R1, [10]",
    "I2: ADD  R2, R1, R3   <- needs R1 from I1 (HAZARD)",
    "I3: SUB  R4, R2, R5",
    "I4: ADD  R6, R4, R7",
    "I5: STORE [12], R6"
};

/* Which stage is instruction 'ins' in at cycle 'cycle'? -1 means not started/finished.
 * Normally stage = cycle - ins. The stall delays every instruction after I1 by 1 cycle. */
int stage_at(int ins, int cycle, int stall_after_cycle) {
    int start = ins + (ins >= 2 && cycle >= stall_after_cycle ? 1 : 0);
    /* Simpler rule: instructions 3..5 (index 2..4) start 1 cycle late. */
    if (ins >= 2) start = ins + 1;
    int s = cycle - start;
    if (s < 0 || s >= STAGES) return -1;
    return s;
}

int main(void) {
    int cycle, ins;
    printf("=== 5-Stage Pipeline (Unit 3) ===\n\n");
    printf("Stages: IF=fetch, ID=decode, EX=execute, MEM=memory, WB=write back\n");
    printf("Hazard: I2 needs R1, which I1 only writes back in cycle 5.\n");
    printf("So the pipeline stalls 1 cycle (bubble) before I3 enters.\n\n");
    printf("Cycle | I1    I2    I3    I4    I5\n");
    printf("------+--------------------------------\n");
    /* 10 cycles: 5 instructions + 4 to fill the pipe + 1 stall = 10. */
    for (cycle = 0; cycle < 10; cycle++) {
        printf("  %d   | ", cycle + 1);
        for (ins = 0; ins < NINSTR; ins++) {
            int s = stage_at(ins, cycle, 0);
            /* The bubble: in cycle 3, I3 has not entered yet - print "--". */
            if (ins == 2 && cycle == 2) printf(" --  ");
            else if (s < 0) printf("      ");
            else printf(" %-4s ", stage_name[s]);
        }
        printf("\n");
    }
    printf("\nWithout a pipeline: 5 instructions x 5 stages = 25 cycles.\n");
    printf("With the pipeline: 10 cycles (5 + 4 to fill + 1 stall bubble).\n");
    printf("Speedup = 25 / 10 = 2.5x, even WITH the hazard stall.\n");
    printf("Without the stall it would be 9 cycles - the hazard costs 1.\n");
    return 0;
}
