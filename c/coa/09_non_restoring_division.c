/* ============================================================================
 * 09_non_restoring_division.c  |  AKTU COA (KCS-302/BCS-302) - Unit 2
 * WHAT:  Divides two unsigned numbers with the non-restoring division
 *        algorithm, printing the step-by-step table like an exam answer.
 * WHY IT MATTERS: Non-restoring division is the faster cousin of restoring
 *        division - it never wastes a step putting a value back. Exams ask
 *        you to compare the two algorithms on the same numbers.
 * HOW IT WORKS: Same shift-left start as restoring. But the rule flips:
 *        if A is positive, subtract M; if A is negative, ADD M instead.
 *        Then set Q0 = 1 if A is positive, else 0. No restore step, ever.
 *        One final fix at the end: if A is still negative, add M once.
 * ========================================================================== */
#include <stdio.h>

void print4(int v) { int i; for (i = 3; i >= 0; i--) putchar(((v >> i) & 1) ? '1' : '0'); }

int main(void) {
    int dividend = 11;   /* Q register, 1011 */
    int divisor  = 3;    /* M, 0011 */
    int A = 0, Q = dividend, count = 4, step = 1;

    printf("=== Non-Restoring Division: %d / %d  (Unit 2) ===\n\n", dividend, divisor);
    printf("Start: A = 0000, Q = "); print4(Q); printf(" (%d), M = ", dividend);
    print4(divisor); printf(" (%d), count = 4\n\n", divisor);
    printf("Step |  A     Q    | Action\n");
    printf("-----+------------+--------------------------------\n");

    while (count > 0) {
        /* 1. Shift (A, Q) left by one. */
        A = (A << 1) | ((Q >> 3) & 1);
        Q = (Q << 1) & 0xF;
        printf("%4d | ", step); print4(A); printf("  "); print4(Q);
        printf("  | shift left\n");
        /* 2. The key rule: A >= 0 -> subtract M, A < 0 -> ADD M. No restore! */
        if (A >= 0) {
            A = A - divisor;
            printf("     | "); print4(A); printf("  "); print4(Q);
            printf("  | A >= 0, so A = A - M\n");
        } else {
            A = A + divisor;
            printf("     | "); print4(A); printf("  "); print4(Q);
            printf("  | A < 0, so A = A + M\n");
        }
        /* 3. Set Q0 from the sign of A: positive -> 1, negative -> 0. */
        if (A >= 0) Q = Q | 1;
        printf("     | "); print4(A); printf("  "); print4(Q);
        printf("  | A %s 0, so Q0 = %d\n", A >= 0 ? ">=" : "<", A >= 0 ? 1 : 0);
        count--; step++;
    }
    /* Final fix-up: if A ended negative, add M once to get the true remainder. */
    if (A < 0) {
        A = A + divisor;
        printf("     | "); print4(A); printf("  "); print4(Q);
        printf("  | final fix: A < 0, so A = A + M\n");
    }
    printf("\nResult: quotient Q = %d, remainder A = %d\n", Q, A);
    printf("Check: %d / %d = %d remainder %d.  %s\n",
           dividend, divisor, dividend / divisor, dividend % divisor,
           (Q == dividend / divisor && A == dividend % divisor) ? "MATCH!" : "MISMATCH");
    printf("Difference from restoring: no step ever 'puts A back' - the\n");
    printf("next step's add/subtract corrects the mistake instead.\n");
    return 0;
}
