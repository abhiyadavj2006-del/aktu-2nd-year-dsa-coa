/*
 * 08 - Polynomial in Two Variables (Represent and Add)
 * -----------------------------------------------------
 * What is this?  A polynomial in x AND y, like 3x^2y + 2xy^2 + 5.
 * Each term now needs three numbers: coefficient, x-exponent and
 * y-exponent. (This builds on file 07 -- same idea, one more exponent.)
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Polynomial
 * Representation). Two-variable polynomials are the natural next
 * step after one variable, and a common exam question.
 * How it works: terms are stored in a linked list sorted by
 * (x-exp, then y-exp), highest first. Addition merges two sorted
 * lists and combines terms that have the SAME x-exp and y-exp.
 *
 * Time complexity: addition O(n + m).
 * Only standard library headers are used. Demo polynomials are fixed.
 */
#include <stdio.h>
#include <stdlib.h>

/* One term: coeff * x^(xexp) * y^(yexp). */
typedef struct Term {
    int coeff;
    int xexp;
    int yexp;
    struct Term *next;
} Term;

Term *new_term(int coeff, int xexp, int yexp) {
    Term *p = (Term *)malloc(sizeof(Term));
    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    p->coeff = coeff;
    p->xexp = xexp;
    p->yexp = yexp;
    p->next = NULL;
    return p;
}

/* Is term `t` "bigger" (comes earlier) than the term (xexp, yexp)?
   Order: larger x-exp first; if x-exp is equal, larger y-exp first. */
int comes_before(Term *t, int xexp, int yexp) {
    if (t->xexp > xexp) return 1;
    if (t->xexp == xexp && t->yexp > yexp) return 1;
    return 0;
}

/* Insert a term in sorted order, combining like terms (same xexp AND yexp).
   Zero terms are not stored. */
Term *insert_term(Term *head, int coeff, int xexp, int yexp) {
    Term *p, *temp;
    if (coeff == 0) {
        return head;
    }
    /* Same exponents as the head? Combine, and drop the term if it is now 0. */
    if (head != NULL && head->xexp == xexp && head->yexp == yexp) {
        head->coeff += coeff;
        if (head->coeff == 0) {
            Term *dead = head;
            head = head->next;
            free(dead);
        }
        return head;
    }
    /* New term is bigger than the head? Insert before the head. */
    if (head == NULL || head->xexp < xexp ||
        (head->xexp == xexp && head->yexp < yexp)) {
        p = new_term(coeff, xexp, yexp);
        p->next = head;
        return p;
    }
    temp = head;
    while (temp->next != NULL && comes_before(temp->next, xexp, yexp)) {
        temp = temp->next;
    }
    if (temp->next != NULL && temp->next->xexp == xexp &&
        temp->next->yexp == yexp) {
        temp->next->coeff += coeff;   /* like term: combine */
        if (temp->next->coeff == 0) {
            Term *dead = temp->next;
            temp->next = dead->next;
            free(dead);
        }
        return head;
    }
    p = new_term(coeff, xexp, yexp);
    p->next = temp->next;
    temp->next = p;
    return head;
}

/* Print like a maths polynomial: 3x^2y + 2xy^2 + 5 */
void display(Term *head) {
    Term *t = head;
    int first = 1;
    if (t == NULL) {
        printf("0\n");
        return;
    }
    while (t != NULL) {
        if (!first && t->coeff > 0) {
            printf(" + ");
        } else if (!first) {
            printf(" - ");
        } else if (t->coeff < 0) {
            printf("-");
        }
        int c = t->coeff < 0 ? -t->coeff : t->coeff;
        /* A coefficient of 1 in front of x or y is not written
           in maths: we write "xy", not "1xy". (A bare "1" stays.) */
        if (!(c == 1 && (t->xexp > 0 || t->yexp > 0))) {
            printf("%d", c);
        }
        if (t->xexp == 1) {
            printf("x");
        } else if (t->xexp > 1) {
            printf("x^%d", t->xexp);
        }
        if (t->yexp == 1) {
            printf("y");
        } else if (t->yexp > 1) {
            printf("y^%d", t->yexp);
        }
        first = 0;
        t = t->next;
    }
    printf("\n");
}

/* Add two polynomials: insert every term of both into the result. */
Term *add(Term *a, Term *b) {
    Term *result = NULL;
    Term *t;
    for (t = a; t != NULL; t = t->next) {
        result = insert_term(result, t->coeff, t->xexp, t->yexp);
    }
    for (t = b; t != NULL; t = t->next) {
        result = insert_term(result, t->coeff, t->xexp, t->yexp);
    }
    return result;
}

void free_poly(Term *head) {
    Term *t;
    while (head != NULL) {
        t = head;
        head = head->next;
        free(t);
    }
}

int main(void) {
    /* P = 3x^2y + 2xy^2 + 5,   Q = 4x^2y + xy + 1  (fixed demo data) */
    Term *P = NULL, *Q = NULL, *sum;

    P = insert_term(P, 3, 2, 1);
    P = insert_term(P, 2, 1, 2);
    P = insert_term(P, 5, 0, 0);
    Q = insert_term(Q, 4, 2, 1);
    Q = insert_term(Q, 1, 1, 1);
    Q = insert_term(Q, 1, 0, 0);

    printf("=== 08 - Polynomial, Two Variables (Unit 1) ===\n\n");
    printf("P(x,y) = ");
    display(P);
    printf("Q(x,y) = ");
    display(Q);

    sum = add(P, Q);
    printf("\nP + Q = ");
    display(sum);

    printf("\nCheck: 3x^2y + 4x^2y = 7x^2y, and 5 + 1 = 6.\n"
           "Only terms with the SAME x-exp AND y-exp can combine --\n"
           "that is why 2xy^2 and xy stay separate.\n");
    free_poly(P);
    free_poly(Q);
    free_poly(sum);
    return 0;
}
