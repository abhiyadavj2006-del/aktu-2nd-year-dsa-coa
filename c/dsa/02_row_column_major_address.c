/*
 * 02 - Row-Major vs Column-Major Address / Index Formulae
 * --------------------------------------------------------
 * What is this?  Shows how a 2-D (or 3-D) array is really stored in
 * memory -- in one straight line -- and how to find the address of
 * any element from its row and column.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Arrays). The address
 * formula is a classic short-answer / numerical exam question.
 * How it works: row-major stores row by row, column-major stores
 * column by column. We compute both addresses from the base address
 * and compare them, plus the 1-D and 3-D formulae.
 *
 * Time complexity: O(1) -- an address is calculated directly, no loop.
 * Only standard library headers are used. No user input -- demo
 * values are fixed inside main().
 */
#include <stdio.h>

/* Address of A[i] in a 1-D array: base + i * size of one element. */
long address_1d(long base, int i, int size) {
    return base + (long)i * size;
}

/* Address of A[i][j] in a 2-D array with `cols` columns (row-major). */
long address_2d_rowmajor(long base, int i, int j, int cols, int size) {
    /* Skip i full rows (i * cols elements), then j elements in this row. */
    return base + ((long)i * cols + j) * size;
}

/* Address of A[i][j] in a 2-D array with `rows` rows (column-major). */
long address_2d_colmajor(long base, int i, int j, int rows, int size) {
    /* Skip j full columns (j * rows elements), then i elements in this column. */
    return base + ((long)j * rows + i) * size;
}

/* Address of A[i][j][k] in a 3-D array [d1][d2][d3] (row-major). */
long address_3d_rowmajor(long base, int i, int j, int k,
                         int d2, int d3, int size) {
    return base + (((long)i * d2 + j) * d3 + k) * size;
}

int main(void) {
    /* Fixed demo values: base address 1000, each int is 4 bytes. */
    long base = 1000;
    int size = 4;          /* sizeof(int) on most systems */
    int rows = 3, cols = 4;

    printf("=== 02 - Row-Major vs Column-Major Address (Unit 1) ===\n\n");
    printf("Assumed base address = %ld, size of int = %d bytes.\n", base, size);

    /* ---- 1-D array ---- */
    printf("\n1) 1-D array A[10]: address of A[3]\n");
    printf("   Formula: base + i * size = %ld + 3 * %d = %ld\n",
           base, size, address_1d(base, 3, size));

    /* ---- 2-D array, 3 rows x 4 columns ---- */
    printf("\n2) 2-D array A[%d][%d]: address of A[1][2]\n", rows, cols);
    printf("   Row-major:    base + (i * cols + j) * size\n");
    printf("               = %ld + (1 * %d + 2) * %d = %ld\n",
           base, cols, size, address_2d_rowmajor(base, 1, 2, cols, size));
    printf("   Column-major: base + (j * rows + i) * size\n");
    printf("               = %ld + (2 * %d + 1) * %d = %ld\n",
           base, rows, size, address_2d_colmajor(base, 1, 2, rows, size));
    printf("   Note: the two answers differ because the storage order differs.\n");

    /* Show the whole layout so the learner can SEE the order. */
    printf("\n3) Storage order of A[3][4] (element = row, column):\n");
    printf("   Row-major:    ");
    {
        int i, j;
        for (i = 0; i < rows; i++)
            for (j = 0; j < cols; j++)
                printf("(%d,%d) ", i, j);
    }
    printf("\n   Column-major: ");
    {
        int i, j;
        for (j = 0; j < cols; j++)
            for (i = 0; i < rows; i++)
                printf("(%d,%d) ", i, j);
    }
    printf("\n");

    /* ---- 3-D array ---- */
    printf("\n4) 3-D array B[2][3][4]: address of B[1][2][3]\n");
    printf("   Row-major: base + ((i * d2 + j) * d3 + k) * size\n");
    printf("            = %ld + ((1 * 3 + 2) * 4 + 3) * %d = %ld\n",
           base, size, address_3d_rowmajor(base, 1, 2, 3, 3, 4, size));

    printf("\nKey idea: C stores arrays row-major. The formula is just\n"
           "\"how many elements come before this one\" x element size.\n");
    return 0;
}
