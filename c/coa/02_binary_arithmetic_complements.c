/* ============================================================================
 * 02_binary_arithmetic_complements.c  |  AKTU COA (KCS-302/BCS-302) - Unit 1
 * WHAT:  Finds 1's and 2's complement of a binary number, and uses 2's
 *        complement to do signed addition and subtraction.
 * WHY IT MATTERS: Computers do NOT subtract directly - they add the 2's
 *        complement. This is how the ALU does A - B, and it is asked in exams.
 * HOW IT WORKS: 1's complement = flip every bit. 2's complement = flip
 *        every bit and add 1. Subtraction A - B = A + (2's complement of B).
 * ========================================================================== */
#include <stdio.h>
#include <string.h>

#define BITS 8   /* we work with 8-bit numbers, like a small register */

/* Flip every bit: 0 becomes 1, 1 becomes 0. */
void ones_complement(const char *bin, char *out) {
    int i;
    for (i = 0; bin[i] != '\0'; i++)
        out[i] = (bin[i] == '0') ? '1' : '0';
    out[i] = '\0';
}

/* Add 1 to a binary string (used to turn 1's into 2's complement). */
void add_one(char *bin) {
    int i = (int)strlen(bin) - 1, carry = 1;
    while (i >= 0 && carry) {
        if (bin[i] == '1') { bin[i] = '0'; }   /* 1 + 1 = 0, carry stays */
        else               { bin[i] = '1'; carry = 0; }
        i--;
    }
}

/* 2's complement = 1's complement + 1. */
void twos_complement(const char *bin, char *out) {
    ones_complement(bin, out);
    add_one(out);
}

/* Add two 8-bit binary strings; returns the carry out of the top bit. */
int binary_add(const char *a, const char *b, char *out) {
    int carry = 0, i;
    for (i = BITS - 1; i >= 0; i--) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        out[i] = (char)('0' + (sum % 2));  /* result bit */
        carry = sum / 2;                    /* 2 or 3 gives a carry */
    }
    out[BITS] = '\0';
    return carry;
}

/* Turn an 8-bit binary string into its signed decimal value. */
int to_decimal(const char *bin) {
    int value = 0, i;
    for (i = 0; i < BITS; i++) value = value * 2 + (bin[i] - '0');
    if (bin[0] == '1') value -= 256;  /* top bit set means negative */
    return value;
}

int main(void) {
    char a[] = "00001101";   /* 13  */
    char b[] = "00000101";   /* 5   */
    char ones[9], twos[9], sum[9], diff[9];
    int carry;

    printf("=== 1's and 2's Complement (Unit 1) ===\n\n");
    printf("Number A = %s  (decimal %d)\n", a, to_decimal(a));
    ones_complement(a, ones);
    twos_complement(a, twos);
    printf("  1's complement of A = %s\n", ones);
    printf("  2's complement of A = %s  (this is -13)\n\n", twos);

    /* Signed addition: 13 + 5 = 18 */
    carry = binary_add(a, b, sum);
    printf("Addition:  %s + %s = %s  (decimal %d, carry out = %d)\n",
           a, b, sum, to_decimal(sum), carry);

    /* Signed subtraction: 13 - 5 = 13 + (-5). -5 is the 2's complement of 5. */
    char neg_b[9];
    twos_complement(b, neg_b);
    carry = binary_add(a, neg_b, diff);
    printf("Subtraction: 13 - 5 = 13 + (%s) = %s  (decimal %d, carry out = %d)\n",
           neg_b, diff, to_decimal(diff), carry);
    printf("  Carry out = 1 here means the subtraction did NOT borrow - result is correct.\n");

    /* Negative result example: 5 - 13 = -8 */
    char neg_a[9];
    twos_complement(a, neg_a);
    binary_add(b, neg_a, diff);
    printf("Subtraction: 5 - 13 = %s  (decimal %d) -> negative, as expected.\n",
           diff, to_decimal(diff));
    return 0;
}
