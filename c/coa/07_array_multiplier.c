/* ============================================================================
 * 07_array_multiplier.c  |  AKTU COA (KCS-302/BCS-302) - Unit 2
 * WHAT:  Multiplies two unsigned binary numbers with an array multiplier -
 *        the grid of AND gates + adders that hardware actually uses.
 * WHY IT MATTERS: It is the fastest simple multiplier: all the partial
 *        products are made at once (in parallel), then added. Exams ask
 *        you to draw the array or find the partial products.
 * HOW IT WORKS: Each bit of the multiplier ANDed with the whole
 *        multiplicand makes one partial product row. Each row is shifted
 *        left by its row number, then all rows are added. We print every
 *        row so you can see the grid, then the sum.
 * ========================================================================== */
#include <stdio.h>

void print_bin(int v, int bits) {
    int i;
    for (i = bits - 1; i >= 0; i--) putchar(((v >> i) & 1) ? '1' : '0');
}

int main(void) {
    int a = 11;   /* multiplicand, 1011 */
    int b = 13;   /* multiplier,   1101 */
    int rows[4];  /* the 4 partial-product rows */
    int total = 0, i;

    printf("=== Array Multiplier: %d x %d  (Unit 2) ===\n\n", a, b);
    printf("A = "); print_bin(a, 4); printf(" (%d)\n", a);
    printf("B = "); print_bin(b, 4); printf(" (%d)\n\n", b);

    printf("Partial products (each row = A AND one bit of B, shifted):\n");
    for (i = 0; i < 4; i++) {
        int bit = (b >> i) & 1;          /* bit i of the multiplier */
        rows[i] = bit ? (a << i) : 0;    /* if the bit is 1, keep A shifted */
        printf("  row %d (B bit %d = %d): ", i, i, bit);
        print_bin(rows[i], 8);
        printf("  = %d\n", rows[i]);
        total += rows[i];                /* add the row into the total */
    }
    printf("\nAdding all rows: ");
    for (i = 0; i < 4; i++) printf("%s%d", i ? " + " : "", rows[i]);
    printf(" = %d\n", total);
    printf("Result: "); print_bin(total, 8); printf(" = %d\n", total);
    printf("Check: %d x %d = %d.  %s\n", a, b, a * b,
           (total == a * b) ? "MATCH!" : "MISMATCH");
    printf("\nIn hardware all 4 rows are made at the SAME time by AND gates,\n");
    printf("then a tree of adders adds them - that is the 'array'.\n");
    return 0;
}
