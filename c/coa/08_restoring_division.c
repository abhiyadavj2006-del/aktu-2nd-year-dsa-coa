/* ============================================================================
 * 08_restoring_division.c  |  AKTU COA (KCS-302/BCS-302) - Unit 2
 * WHAT:  Divides two unsigned numbers with the restoring division
 *        algorithm, printing the step-by-step table like an exam answer.
 * WHY IT MATTERS: Restoring division is the basic division algorithm in
 *        the syllabus - the one you must be able to do by hand. It is the
 *        "try it, and put it back if it went negative" method.
 * HOW IT WORKS: Keep (A, Q) as one long register. Each step: shift left,
 *        subtract the divisor from A. If A went negative, RESTORE it (add
 *        the divisor back) and put a 0 in the lowest bit of Q; otherwise
 *        put a 1. At the end, A = remainder, Q = quotient.
 * ========================================================================== */
#include <stdio.h>

void print4(int v) { int i; for (i = 3; i >= 0; i--) putchar(((v >> i) & 1) ? '1' : '0'); }

int main(void) {
    int dividend = 11;   /* Q register, 1011 */
    int divisor  = 3;    /* M, 0011 */
    int A = 0;           /* accumulator, starts at 0 */
    int Q = dividend;
    int count = 4;       /* one step per bit */
    int step = 1;

    printf("=== Restoring Division: %d / %d  (Unit 2) ===\n\n", dividend, divisor);
    printf("Start: A = 0000, Q = "); print4(Q); printf(" (%d), M = ", dividend);
    print4(divisor); printf(" (%d), count = 4\n\n", divisor);
    printf("Step |  A     Q    | Action\n");
    printf("-----+------------+--------------------------------\n");

    while (count > 0) {
        /* 1. Shift (A, Q) left by one: top bit of Q moves into A. */
        A = (A << 1) | ((Q >> 3) & 1);
        Q = (Q << 1) & 0xF;
        printf("%4d | ", step); print4(A); printf("  "); print4(Q);
        printf("  | shift left\n");
        /* 2. Try the subtraction: A = A - M. */
        A = A - divisor;
        printf("     | "); print4(A); printf("  "); print4(Q);
        printf("  | A = A - M\n");
        /* 3. If A is negative, restore it and put 0 in Q0; else put 1. */
        if (A < 0) {
            A = A + divisor;   /* RESTORE: add M back */
            printf("     | "); print4(A); printf("  "); print4(Q);
            printf("  | A < 0, so restore A and set Q0 = 0\n");
        } else {
            Q = Q | 1;         /* set the lowest bit of Q to 1 */
            printf("     | "); print4(A); printf("  "); print4(Q);
            printf("  | A >= 0, so set Q0 = 1\n");
        }
        count--; step++;
    }
    printf("\nResult: quotient Q = %d, remainder A = %d\n", Q, A);
    printf("Check: %d / %d = %d remainder %d.  %s\n",
           dividend, divisor, dividend / divisor, dividend % divisor,
           (Q == dividend / divisor && A == dividend % divisor) ? "MATCH!" : "MISMATCH");
    return 0;
}
