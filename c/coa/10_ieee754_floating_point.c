/* ============================================================================
 * 10_ieee754_floating_point.c  |  AKTU COA (KCS-302/BCS-302) - Unit 2
 * WHAT:  Encodes a decimal number into IEEE 754 single-precision float
 *        (32 bits) and decodes a 32-bit pattern back into a decimal.
 * WHY IT MATTERS: This is how EVERY computer stores decimal numbers like
 *        3.14. Exams ask you to write the sign, exponent and mantissa for
 *        a given number - this shows all three, bit by bit.
 * HOW IT WORKS: 32 bits = 1 sign bit + 8 exponent bits (with a bias of
 *        127) + 23 mantissa bits (the fraction after the leading 1).
 *        We use a union so the same 32 bits can be read as a float or as
 *        an integer - no bit-twiddling tricks needed.
 * ========================================================================== */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* Print a 32-bit value as binary, grouped as sign | exponent | mantissa. */
void print_bits(uint32_t bits) {
    int i;
    for (i = 31; i >= 0; i--) {
        putchar((bits >> i) & 1 ? '1' : '0');
        if (i == 31 || i == 23) putchar(' ');   /* spaces after sign and exponent */
    }
}

/* Break a float into its three IEEE 754 parts and print them. */
void encode(float f) {
    uint32_t bits;
    memcpy(&bits, &f, sizeof(bits));   /* copy the float's 32 bits into an integer */
    uint32_t sign = (bits >> 31) & 1;
    uint32_t exponent = (bits >> 23) & 0xFF;
    uint32_t mantissa = bits & 0x7FFFFF;
    printf("Number: %g\n", f);
    printf("  Bits    : "); print_bits(bits); printf("\n");
    printf("  Sign    : %u  (%s)\n", sign, sign ? "negative" : "positive");
    printf("  Exponent: %u (stored) - 127 (bias) = %d (real exponent)\n",
           exponent, (int)exponent - 127);
    printf("  Mantissa: %u (the fraction bits after the hidden leading 1)\n\n", mantissa);
}

/* Take a 32-bit pattern and show what float it means. */
void decode(uint32_t bits) {
    float f;
    memcpy(&f, &bits, sizeof(f));      /* copy the 32 bits into a float */
    printf("Bits: "); print_bits(bits);
    printf("  ->  float value = %g\n", f);
}

int main(void) {
    printf("=== IEEE 754 Single-Precision Float (Unit 2) ===\n");
    printf("Layout: [sign: 1 bit] [exponent: 8 bits, bias 127] [mantissa: 23 bits]\n\n");
    encode(5.75f);    /* 5.75 = 101.11 binary = 1.0111 x 2^2 : easy to verify */
    encode(-0.5f);
    encode(1.0f);
    printf("Decoding a known pattern back:\n");
    decode(0x40B80000u);   /* the bits for 5.75, from the encode above */
    decode(0xBF000000u);   /* the bits for -0.5 */
    printf("\nCheck: 5.75 decodes to 5.75, -0.5 decodes to -0.5.\n");
    printf("That is why 0.1 + 0.2 is not exactly 0.3 in a computer -\n");
    printf("most decimals cannot be written exactly in 23 mantissa bits.\n");
    return 0;
}
