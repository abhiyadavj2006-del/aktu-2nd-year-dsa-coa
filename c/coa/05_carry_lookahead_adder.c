/* ============================================================================
 * 05_carry_lookahead_adder.c  |  AKTU COA (KCS-302/BCS-302) - Unit 2
 * WHAT:  Adds two 8-bit numbers two ways - ripple-carry (slow, one bit at
 *        a time) and carry-lookahead (fast, all carries worked out at once).
 * WHY IT MATTERS: The adder is the heart of the ALU. Exams ask why the
 *        lookahead adder is faster and ask you to find generate (G) and
 *        propagate (P) signals for given bits.
 * HOW IT WORKS: For each bit, G = A AND B (this bit MAKES a carry) and
 *        P = A XOR B (this bit PASSES a carry along). Ripple waits for the
 *        carry to walk bit by bit; lookahead computes every carry from G
 *        and P in one go. We count the steps each method needs.
 * ========================================================================== */
#include <stdio.h>

#define BITS 8

/* Print an 8-bit number as binary, e.g. 01010111. */
void print_bin(int n) {
    int i;
    for (i = BITS - 1; i >= 0; i--) putchar(((n >> i) & 1) ? '1' : '0');
}

/* Ripple-carry: add bit by bit, each bit waits for the previous carry. */
int ripple_add(int a, int b, int *steps) {
    int carry = 0, sum = 0, i;
    *steps = 0;
    for (i = 0; i < BITS; i++) {
        int abit = (a >> i) & 1, bbit = (b >> i) & 1;
        int s = abit ^ bbit ^ carry;              /* sum bit */
        carry = (abit & bbit) | (carry & (abit ^ bbit)); /* next carry */
        sum |= (s << i);
        (*steps)++;   /* one full-adder delay per bit - they happen in series */
    }
    return sum;
}

/* Carry-lookahead: first find G and P for every bit, then all carries at once. */
int lookahead_add(int a, int b, int *steps) {
    int g[BITS], p[BITS], c[BITS + 1], sum = 0, i;
    for (i = 0; i < BITS; i++) {
        int abit = (a >> i) & 1, bbit = (b >> i) & 1;
        g[i] = abit & bbit;   /* generate: this bit creates a carry by itself */
        p[i] = abit ^ bbit;   /* propagate: this bit passes a carry through  */
    }
    c[0] = 0;                 /* no carry into bit 0 */
    /* Each carry = G of this bit, OR (P of this bit AND the carry before it). */
    for (i = 0; i < BITS; i++)
        c[i + 1] = g[i] | (p[i] & c[i]);
    for (i = 0; i < BITS; i++) sum |= ((p[i] ^ c[i]) << i);
    *steps = 2;   /* only 2 levels of logic: make G/P, then make all carries */
    printf("  G (generate) : ");
    for (i = BITS - 1; i >= 0; i--) printf("%d", g[i]);
    printf("\n  P (propagate): ");
    for (i = BITS - 1; i >= 0; i--) printf("%d", p[i]);
    printf("\n  Carries C0..C8: ");
    for (i = 0; i <= BITS; i++) printf("%d", c[i]);
    printf("\n");
    return sum;
}

int main(void) {
    int a = 0x5A, b = 0x3C;   /* 90 + 60 = 150, a nice checkable example */
    int steps_r, steps_l, sum_r, sum_l;
    printf("=== Ripple-Carry vs Carry-Lookahead Adder (Unit 2) ===\n\n");
    printf("A = "); print_bin(a); printf("  (%d)\n", a);
    printf("B = "); print_bin(b); printf("  (%d)\n\n", b);

    sum_r = ripple_add(a, b, &steps_r);
    printf("Ripple-carry adder:\n  Sum = "); print_bin(sum_r);
    printf("  (%d), steps (delays) = %d  (one per bit, in series)\n\n", sum_r, steps_r);

    printf("Carry-lookahead adder:\n");
    sum_l = lookahead_add(a, b, &steps_l);
    printf("  Sum = "); print_bin(sum_l);
    printf("  (%d), steps (delays) = %d  (all carries in parallel)\n\n", sum_l, steps_l);

    printf("Both answers match: %s. Lookahead is %d steps vs ripple's %d.\n",
           (sum_r == sum_l) ? "YES" : "NO", steps_l, steps_r);
    printf("That is why real CPUs use lookahead adders - speed, same answer.\n");
    return 0;
}
