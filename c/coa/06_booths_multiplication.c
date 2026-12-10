/* ============================================================================
 * 06_booths_multiplication.c  |  AKTU COA (KCS-302/BCS-302) - Unit 2
 * WHAT:  Multiplies two signed numbers with Booth's algorithm, printing the
 *        step-by-step table (A, Q, Q-1, count) exactly like exam answers.
 * WHY IT MATTERS: Booth's algorithm is THE standard exam question on signed
 *        multiplication - it handles negative numbers correctly, and the
 *        table is what the examiner wants to see.
 * HOW IT WORKS: Look at the last two bits (Q0 and Q-1):
 *        01 -> add the multiplicand,  10 -> subtract it,  00/11 -> do
 *        nothing. Then shift everything right (arithmetic shift, so the
 *        sign bit is kept). Repeat once per bit. The answer is A followed
 *        by Q. Uses only simple code - no clever tricks.
 * ========================================================================== */
#include <stdio.h>

/* Print the lowest 4 bits of a value (two's complement for negatives). */
void print4(int v) {
    int i;
    for (i = 3; i >= 0; i--) putchar(((v >> i) & 1) ? '1' : '0');
}

int main(void) {
    int M = -3;        /* multiplicand (the number we add/subtract) */
    int Q = 5;         /* multiplier   (the number we multiply BY)   */
    int mult = Q;      /* keep the original multiplier for the final check */
    int A = 0;         /* accumulator, starts at 0 */
    int Qminus1 = 0;   /* the extra bit Q-1, starts at 0 */
    int count = 4;     /* one step per bit of the multiplier */
    int step = 1;

    printf("=== Booth's Algorithm: (%d) x (%d)  (Unit 2) ===\n\n", M, Q);
    printf("M = %d (", M); print4(M); printf("),  Q = %d (", Q); print4(Q);
    printf("),  A = 0, Q-1 = 0, count = 4\n\n");
    printf("Step |  A     Q     Q-1 | Action\n");
    printf("-----+---------------+----------------------------\n");

    while (count > 0) {
        int q0 = Q & 1;   /* the lowest bit of Q */
        const char *action;
        /* The Booth rule: look at the pair (Q0, Q-1). */
        if (q0 == 0 && Qminus1 == 1) {
            A = A + M; action = "Q0Q-1 = 01 : A = A + M";
        } else if (q0 == 1 && Qminus1 == 0) {
            A = A - M; action = "Q0Q-1 = 10 : A = A - M";
        } else {
            action = "Q0Q-1 = 00 or 11 : no add/subtract";
        }
        printf("%4d | ", step);
        print4(A); printf("  "); print4(Q); printf("   %d  | %s\n", Qminus1, action);

        /* Arithmetic shift right of (A, Q, Q-1) together: sign bit is kept. */
        Qminus1 = Q & 1;                 /* old Q0 becomes the new Q-1 */
        Q = (Q >> 1) | ((A & 1) << 3);   /* lowest bit of A drops into top of Q */
        A = A >> 1;                      /* arithmetic shift keeps the sign */
        printf("     | ");
        print4(A); printf("  "); print4(Q); printf("   %d  | arithmetic shift right\n", Qminus1);
        count--; step++;
    }
    /* The 8-bit answer is A followed by Q. */
    int result = (A << 4) | (Q & 0xF);
    if (result >= 128) result -= 256;    /* turn 8-bit two's complement into a signed number */
    printf("\nFinal: A = "); print4(A); printf(", Q = "); print4(Q);
    printf("  -> result = %d\n", result);
    printf("Check: %d x %d = %d.  %s\n", M, mult, M * mult,
           (result == M * mult) ? "MATCH - Booth's algorithm works!" : "MISMATCH");
    return 0;
}
