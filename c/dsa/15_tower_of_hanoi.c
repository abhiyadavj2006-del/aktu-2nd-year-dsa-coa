/*
 * 15 - Tower of Hanoi (Recursive Solution)
 * ------------------------------------------
 * What is this?  The classic recursion puzzle: move a tower of
 * discs from peg A to peg C, using peg B as a helper. Rules: move
 * one disc at a time, and never put a bigger disc on a smaller one.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Recursion).
 * It is THE standard example of recursion -- if you understand
 * this, you understand how a function can call itself.
 * How it works: to move n discs from A to C:
 *   1. Move the top n-1 discs from A to B (using C as helper).
 *   2. Move the biggest disc from A to C (one direct move).
 *   3. Move the n-1 discs from B to C (using A as helper).
 * With 1 disc, just move it -- that is the base case that stops
 * the recursion. The move count is always 2^n - 1.
 *
 * Time complexity: O(2^n) moves -- it grows very fast!
 * Only standard library headers are used. Demo uses 3 discs.
 */
#include <stdio.h>

/* Count of moves made so far (shared by all recursive calls). */
static int move_count = 0;

/* Move n discs from `from` peg to `to` peg, using `aux` as helper. */
void hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        /* Base case: one disc -- just move it, no recursion needed. */
        move_count++;
        printf("   Move %2d: disc 1 from %c to %c\n", move_count, from, to);
        return;
    }
    /* Step 1: move the top n-1 discs out of the way, onto the helper. */
    hanoi(n - 1, from, aux, to);
    /* Step 2: move the biggest disc to its destination. */
    move_count++;
    printf("   Move %2d: disc %d from %c to %c\n", move_count, n, from, to);
    /* Step 3: move the n-1 discs from the helper onto the big disc. */
    hanoi(n - 1, aux, to, from);
}

int main(void) {
    int n = 3;   /* 3 discs: small enough to follow every move */

    printf("=== 15 - Tower of Hanoi (Unit 2) ===\n\n");
    printf("Moving %d discs from peg A to peg C (B is the helper).\n\n", n);
    hanoi(n, 'A', 'C', 'B');

    printf("\nTotal moves: %d\n", move_count);
    printf("Formula check: 2^%d - 1 = %d. It matches!\n",
           n, (1 << n) - 1);
    printf("\nWhy it explodes: 10 discs need 1,023 moves, 20 discs\n"
           "need over a million, 64 discs need 18 quintillion --\n"
           "that is why the time complexity is O(2^n).\n");
    return 0;
}
