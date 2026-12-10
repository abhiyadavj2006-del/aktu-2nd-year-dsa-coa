/*
 * 07 - Polynomial in One Variable (Add, Subtract, Multiply)
 * ----------------------------------------------------------
 * What is this?  A polynomial like 3x^2 + 2x + 5, stored as a linked
 * list where each node holds one term: coefficient and exponent.
 * (This builds directly on the linked list from file 04.)
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Polynomial
 * Representation). A standard application of linked lists in exams.
 * How it works: terms are kept sorted by exponent, highest first.
 * Add/subtract merge two sorted lists, combining like terms (same
 * exponent). Multiply takes every term of A times every term of B
 * and adds the results together.
 *
 * Time complexity: add/subtract O(n + m), multiply O(n * m).
 * Only standard library headers are used. Demo polynomials are fixed.
 */
#include <stdio.h>
#include <stdlib.h>

/* One term: coefficient * x^exp. Terms are linked in decreasing exp. */
typedef struct Term {
    int coeff;
    int exp;
    struct Term *next;
} Term;

Term *new_term(int coeff, int exp) {
    Term *p = (Term *)malloc(sizeof(Term));
    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    p->coeff = coeff;
    p->exp = exp;
    p->next = NULL;
    return p;
}

/* Insert a term into a polynomial kept sorted by decreasing exponent.
   If a term with the same exponent exists, the coefficients are added.
   Terms that become 0 are dropped (we do not store zero terms). */
Term *insert_term(Term *head, int coeff, int exp) {
    Term *p, *temp;
    if (coeff == 0) {
        return head;           /* zero term: nothing to store */
    }
    /* Insert at the head if the list is empty or this exp is biggest. */
    if (head == NULL || exp > head->exp) {
        p = new_term(coeff, exp);
        p->next = head;
        return p;
    }
    temp = head;
    /* Walk until we find the right place (or the same exponent). */
    while (temp->next != NULL && temp->next->exp > exp) {
        temp = temp->next;
    }
    if (temp->exp == exp) {
        temp->coeff += coeff;  /* same exponent: combine */
        return head;
    }
    if (temp->next != NULL && temp->next->exp == exp) {
        temp->next->coeff += coeff;
        if (temp->next->coeff == 0) {   /* became zero: remove the node */
            Term *dead = temp->next;
            temp->next = dead->next;
            free(dead);
        }
        return head;
    }
    /* Insert a fresh node after `temp`. */
    p = new_term(coeff, exp);
    p->next = temp->next;
    temp->next = p;
    return head;
}

/* Print like a maths polynomial: 3x^2 + 2x + 5 */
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
        /* Print the absolute value (the sign was printed above). */
        int c = t->coeff < 0 ? -t->coeff : t->coeff;
        if (t->exp == 0) {
            printf("%d", c);
        } else if (t->exp == 1) {
            printf("%dx", c);
        } else {
            printf("%dx^%d", c, t->exp);
        }
        first = 0;
        t = t->next;
    }
    printf("\n");
}

/* Add two polynomials: merge, combining like terms. */
Term *add(Term *a, Term *b) {
    Term *result = NULL;
    Term *t;
    for (t = a; t != NULL; t = t->next) {
        result = insert_term(result, t->coeff, t->exp);
    }
    for (t = b; t != NULL; t = t->next) {
        result = insert_term(result, t->coeff, t->exp);
    }
    return result;
}

/* Subtract b from a: add a, then add b with flipped signs. */
Term *subtract(Term *a, Term *b) {
    Term *result = NULL;
    Term *t;
    for (t = a; t != NULL; t = t->next) {
        result = insert_term(result, t->coeff, t->exp);
    }
    for (t = b; t != NULL; t = t->next) {
        result = insert_term(result, -t->coeff, t->exp);
    }
    return result;
}

/* Multiply: every term of a times every term of b.
   (coeffs multiply, exponents add.) */
Term *multiply(Term *a, Term *b) {
    Term *result = NULL;
    Term *ta, *tb;
    for (ta = a; ta != NULL; ta = ta->next) {
        for (tb = b; tb != NULL; tb = tb->next) {
            result = insert_term(result,
                                 ta->coeff * tb->coeff,
                                 ta->exp + tb->exp);
        }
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
    /* P = 3x^2 + 2x + 5,  Q = 4x + 1  (fixed demo data) */
    Term *P = NULL, *Q = NULL;
    Term *sum, *diff, *prod;

    P = insert_term(P, 3, 2);
    P = insert_term(P, 2, 1);
    P = insert_term(P, 5, 0);
    Q = insert_term(Q, 4, 1);
    Q = insert_term(Q, 1, 0);

    printf("=== 07 - Polynomial, One Variable (Unit 1) ===\n\n");
    printf("P(x) = ");
    display(P);
    printf("Q(x) = ");
    display(Q);

    sum = add(P, Q);
    printf("\nP + Q = ");
    display(sum);

    diff = subtract(P, Q);
    printf("P - Q = ");
    display(diff);

    prod = multiply(P, Q);
    printf("P * Q = ");
    display(prod);

    printf("\nCheck multiply by hand: (3x^2 + 2x + 5)(4x + 1) =\n"
           "12x^3 + 3x^2 + 8x^2 + 2x + 20x + 5 = 12x^3 + 11x^2 + 22x + 5.\n");
    free_poly(P);
    free_poly(Q);
    free_poly(sum);
    free_poly(diff);
    free_poly(prod);
    return 0;
}
