/*
 * 03 - Sparse Matrix (Triplet Representation, Transpose, Addition)
 * ------------------------------------------------------------------
 * What is this?  A "sparse" matrix is one where most entries are 0.
 * Instead of storing all those zeros, we store only the non-zero
 * entries as (row, column, value) triples, called triplets.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Sparse Matrices).
 * It saves a lot of memory and is a standard exam topic.
 * How it works: the first triplet stores (rows, columns, count).
 * Every later triplet stores one non-zero value. Transpose swaps
 * row and column in each triplet; addition merges two sorted
 * triplet lists, adding values that share the same position.
 *
 * Time complexity: transpose O(n) triplets, addition O(n + m).
 * Only standard library headers are used. Demo matrices are fixed.
 */
#include <stdio.h>

#define MAX_TERMS 100

/* One triplet: one non-zero entry of the matrix. */
typedef struct {
    int row;
    int col;
    int value;
} Triplet;

/* The first element, terms[0], is a header: rows, cols, number of terms. */
void display_triplets(Triplet terms[], const char *name) {
    int i;
    int count = terms[0].value;
    printf("%s: %d x %d matrix, %d non-zero term(s)\n",
           name, terms[0].row, terms[0].col, count);
    printf("   (row, col, value): ");
    for (i = 1; i <= count; i++) {
        printf("(%d,%d,%d) ", terms[i].row, terms[i].col, terms[i].value);
    }
    printf("\n");
}

/* Print the full matrix (with zeros) so the learner can check the result. */
void display_full(Triplet terms[]) {
    int rows = terms[0].row, cols = terms[0].col;
    int count = terms[0].value;
    int i, j, t;
    for (i = 0; i < rows; i++) {
        printf("   ");
        for (j = 0; j < cols; j++) {
            int v = 0;   /* assume zero until a triplet says otherwise */
            for (t = 1; t <= count; t++) {
                if (terms[t].row == i && terms[t].col == j) {
                    v = terms[t].value;
                }
            }
            printf("%3d ", v);
        }
        printf("\n");
    }
}

/* Transpose: swap row and column of every triplet, then re-sort by
   (row, col) so the result stays in the usual row-major triplet order. */
void transpose(Triplet a[], Triplet b[]) {
    int count = a[0].value;
    int i, j, k;
    /* Header of the answer: rows and columns swap places. */
    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].value = count;
    /* Simple approach: for each row of the transposed matrix (that is,
       each column of the original), copy the matching triplets in order. */
    k = 1;
    for (i = 0; i < a[0].col; i++) {        /* new row = old column */
        for (j = 1; j <= count; j++) {
            if (a[j].col == i) {
                b[k].row = a[j].col;        /* swap */
                b[k].col = a[j].row;
                b[k].value = a[j].value;
                k++;
            }
        }
    }
}

/* Add two matrices of the same size, both in triplet form.
   Both inputs must already be sorted by (row, col). */
int add(Triplet a[], Triplet b[], Triplet c[]) {
    int i = 1, j = 1, k = 1;   /* walk through a, b, and the answer c */
    int na = a[0].value, nb = b[0].value;

    if (a[0].row != b[0].row || a[0].col != b[0].col) {
        printf("Addition failed: matrix sizes differ.\n");
        return 0;
    }
    c[0].row = a[0].row;
    c[0].col = a[0].col;

    /* Merge like in merge-sort: always take the triplet that comes
       first in (row, col) order; if both are at the same spot, add. */
    while (i <= na && j <= nb) {
        if (a[i].row < b[j].row ||
            (a[i].row == b[j].row && a[i].col < b[j].col)) {
            c[k++] = a[i++];                       /* a's term comes first */
        } else if (b[j].row < a[i].row ||
                   (b[j].row == a[i].row && b[j].col < a[i].col)) {
            c[k++] = b[j++];                       /* b's term comes first */
        } else {
            /* Same position: add the values. Skip it if the sum is 0. */
            int sum = a[i].value + b[j].value;
            if (sum != 0) {
                c[k].row = a[i].row;
                c[k].col = a[i].col;
                c[k].value = sum;
                k++;
            }
            i++;
            j++;
        }
    }
    /* Copy any leftover terms from a or b. */
    while (i <= na) c[k++] = a[i++];
    while (j <= nb) c[k++] = b[j++];
    c[0].value = k - 1;
    return 1;
}

int main(void) {
    /* Matrix A (4x5): only 4 non-zero entries, the rest are zeros. */
    Triplet A[MAX_TERMS] = {{4, 5, 4}, {0, 1, 5}, {1, 3, 8}, {2, 0, 3}, {3, 4, 9}};
    /* Matrix B (4x5): same size, so addition is possible. */
    Triplet B[MAX_TERMS] = {{4, 5, 3}, {0, 1, 2}, {1, 3, 1}, {3, 0, 7}};
    Triplet T[MAX_TERMS], C[MAX_TERMS];

    printf("=== 03 - Sparse Matrix (Unit 1) ===\n\n");

    printf("Matrix A (full form):\n");
    display_full(A);
    display_triplets(A, "A in triplets");

    printf("\nMatrix B (full form):\n");
    display_full(B);
    display_triplets(B, "B in triplets");

    printf("\nTranspose of A:\n");
    transpose(A, T);
    display_full(T);
    display_triplets(T, "Transpose(A) in triplets");

    printf("\nA + B:\n");
    if (add(A, B, C)) {
        display_full(C);
        display_triplets(C, "A + B in triplets");
    }

    printf("\nMemory saved: A has 4 x 5 = 20 cells but only 4 triplets\n"
           "are stored. That is the whole point of a sparse matrix.\n");
    return 0;
}
