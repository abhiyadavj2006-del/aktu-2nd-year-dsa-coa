/* ============================================================================
 * 14_microprogrammed_control.c  |  AKTU COA (KCS-302/BCS-302) - Unit 3
 * WHAT:  Shows horizontal vs vertical microprogramming - two ways of
 *        storing the control signals that run the CPU - and executes a
 *        tiny microprogram (a few micro-instructions) to add two numbers.
 * WHY IT MATTERS: Control-unit design is a Unit 3 exam topic. Horizontal
 *        = one bit per signal (wide, fast, big). Vertical = a short code
 *        that is decoded (narrow, small, slower). This makes the trade-off
 *        concrete with real numbers.
 * HOW IT WORKS: A tiny control store holds 4 micro-instructions for
 *        "ADD R1, R2". Each micro-instruction lists its micro-operations
 *        in plain words. A horizontal version stores every signal as its
 *        own bit; a vertical version stores a short opcode instead.
 * ========================================================================== */
#include <stdio.h>

/* One micro-operation, written in plain words a beginner can read. */
typedef struct {
    const char *text;   /* what this micro-instruction does */
    int signals;        /* how many control signals it turns on (horizontal bits) */
} MicroInstr;

int main(void) {
    /* The microprogram for ADD R1, R2 : 4 micro-instructions. */
    MicroInstr program[4] = {
        {"MAR <- PC ; PC <- PC + 1        (fetch: point at the instruction)", 2},
        {"MDR <- M[MAR] ; IR <- MDR      (fetch: read the instruction)",    2},
        {"R1 <- R1 + R2                  (execute: the actual addition)",   1},
        {"END                            (microprogram finished)",          0}
    };
    int R1 = 20, R2 = 22;   /* the registers the microprogram will add */
    int i, total_signals = 0;

    printf("=== Microprogrammed Control: Horizontal vs Vertical (Unit 3) ===\n\n");
    printf("Task: execute ADD R1, R2   (R1 = %d, R2 = %d)\n\n", R1, R2);
    printf("Microprogram (control store):\n");
    for (i = 0; i < 4; i++) {
        printf("  u%d: %s\n", i, program[i].text);
        total_signals += program[i].signals;
    }
    printf("\nExecuting the micro-instructions one by one:\n");
    printf("  u0: MAR and PC updated (fetch starts)\n");
    printf("  u1: instruction read into IR (fetch ends)\n");
    R1 = R1 + R2;
    printf("  u2: R1 <- R1 + R2  ->  R1 is now %d\n", R1);
    printf("  u3: END\n\n");

    printf("--- Horizontal vs vertical microinstruction ---\n");
    printf("Horizontal: one bit for EVERY control signal.\n");
    printf("  Suppose the CPU has 32 control signals -> each micro-\n");
    printf("  instruction is 32 bits wide. This microprogram uses %d signal\n", total_signals);
    printf("  bits in total, but the store is 4 words x 32 bits = 128 bits.\n");
    printf("  Fast: no decoding needed - each bit drives a signal directly.\n\n");
    printf("Vertical: one short code per micro-operation, then a decoder.\n");
    printf("  Suppose 16 different micro-operations -> a 4-bit code is enough.\n");
    printf("  Each micro-instruction is only 4 bits: 4 words x 4 bits = 16 bits.\n");
    printf("  Small: 16 bits vs 128 bits (8x smaller store).\n");
    printf("  Slower: the decoder must turn the 4-bit code into signals.\n\n");
    printf("Trade-off: horizontal = fast + big, vertical = small + slower.\n");
    printf("Real CPUs often use a mix of both.\n");
    return 0;
}
