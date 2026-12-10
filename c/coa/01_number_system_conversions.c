/* ============================================================================
 * 01_number_system_conversions.c  |  AKTU COA (KCS-302/BCS-302) - Unit 1
 * WHAT:  Converts a number between decimal, binary, octal and hexadecimal,
 *        including the fractional part (e.g. 25.625).
 * WHY IT MATTERS: Number systems are the very first COA topic - computers
 *        store everything in binary, and exams ask these conversions often.
 * HOW IT WORKS: Repeatedly divide by the target base for the integer part,
 *        and repeatedly multiply by the base for the fraction part.
 * NOTE: No user input - all demo numbers are fixed below, just run it.
 * ========================================================================== */
#include <stdio.h>
#include <string.h>

/* Convert an integer to the given base (2, 8 or 16) and store the text. */
void int_to_base(int n, int base, char *out) {
    char digits[] = "0123456789ABCDEF"; /* digit symbols, 0-9 then A-F */
    char temp[64];
    int i = 0;
    if (n == 0) { strcpy(out, "0"); return; }
    while (n > 0) {               /* keep dividing by base, keep remainders */
        temp[i++] = digits[n % base];
        n = n / base;
    }
    temp[i] = '\0';
    /* Remainders came out backwards, so reverse them into 'out'. */
    int j;
    for (j = 0; j < i; j++) out[j] = temp[i - 1 - j];
    out[i] = '\0';
}

/* Convert a fraction (0 <= f < 1) to the given base, up to 6 digits. */
void frac_to_base(double f, int base, char *out) {
    char digits[] = "0123456789ABCDEF";
    int i = 0;
    while (f > 0 && i < 6) {      /* keep multiplying by base, take whole part */
        f = f * base;
        int whole = (int)f;       /* the digit for this place */
        out[i++] = digits[whole];
        f = f - whole;            /* keep only the leftover fraction */
    }
    out[i] = '\0';
}

/* Print one number in all four bases, integer + fraction. */
void show_all(double num) {
    int whole = (int)num;
    double frac = num - whole;
    char b[64], o[64], h[64], fb[64], fo[64], fh[64];
    int_to_base(whole, 2, b);  int_to_base(whole, 8, o);  int_to_base(whole, 16, h);
    frac_to_base(frac, 2, fb); frac_to_base(frac, 8, fo); frac_to_base(frac, 16, fh);
    printf("Decimal : %g\n", num);
    printf("  Binary : %s.%s\n", b, frac > 0 ? fb : "0");
    printf("  Octal  : %s.%s\n", o, frac > 0 ? fo : "0");
    printf("  Hex    : %s.%s\n\n", h, frac > 0 ? fh : "0");
}

int main(void) {
    printf("=== Number System Conversions (Unit 1) ===\n\n");
    show_all(25.625);   /* a number with a fraction, easy to check by hand */
    show_all(255);      /* 255 = 11111111 binary = FF hex : a classic */
    show_all(42);
    printf("Check: 25.625 decimal = 11001.101 binary (25=11001, .625=.101)\n");
    return 0;
}
