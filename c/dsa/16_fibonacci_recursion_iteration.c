/*
 * 16 - Fibonacci: Recursion vs Iteration
 * ----------------------------------------
 * What is this?  The Fibonacci series (0, 1, 1, 2, 3, 5, 8, ...),
 * where each number is the sum of the two before it. We compute it
 * two ways -- recursion and a simple loop -- and compare them.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 2 (Recursion).
 * Fibonacci is the classic warning that recursion is not always
 * the best tool: the naive recursive version repeats a LOT of work.
 * How it works:
 *   Recursive: fib(n) = fib(n-1) + fib(n-2), with fib(0)=0, fib(1)=1.
 *   Iterative: keep the last two numbers in variables and walk up.
 * We also count how many function calls recursion makes, so you
 * can SEE the wasted work.
 *
 * Time complexity: recursive O(2^n) -- very slow; iterative O(n).
 * Only standard library headers are used. Demo data is fixed.
 */
#include <stdio.h>

/* Count how many times the recursive function is called. */
static long recursive_calls = 0;

/* Recursive Fibonacci. Simple to write -- but wasteful: fib(5)
   recomputes fib(3) twice, fib(2) three times, and so on. */
long fib_recursive(int n) {
    recursive_calls++;
    if (n <= 1) {
        return n;              /* base cases: fib(0)=0, fib(1)=1 */
    }
    return fib_recursive(n - 1) + fib_recursive(n - 2);
}

/* Iterative Fibonacci: just remember the previous two numbers. */
long fib_iterative(int n) {
    long a = 0, b = 1, temp;
    int i;
    if (n <= 1) {
        return n;
    }
    /* After each step, (a, b) holds (fib(i-1), fib(i)). */
    for (i = 2; i <= n; i++) {
        temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

int main(void) {
    int n;
    printf("=== 16 - Fibonacci: Recursion vs Iteration (Unit 2) ===\n\n");

    printf("First 11 Fibonacci numbers (iterative):\n   ");
    for (n = 0; n <= 10; n++) {
        printf("%ld ", fib_iterative(n));
    }
    printf("\n\n");

    printf("Same answer, two methods -- and the cost of each:\n");
    printf("%4s %12s %18s %14s\n", "n", "fib(n)", "recursive calls", "iterative steps");
    printf("------------------------------------------------------\n");
    for (n = 5; n <= 20; n += 5) {
        recursive_calls = 0;
        long value = fib_recursive(n);
        long calls = recursive_calls;
        printf("%4d %12ld %18ld %14d\n", n, value, calls, n);
    }

    printf("\nFor n = 20, recursion needs 21,891 calls to compute a\n"
           "number the loop finds in 20 steps. Same answer, wildly\n"
           "different cost -- that is why we study time complexity.\n"
           "Lesson: recursion is elegant, but check whether it\n"
           "repeats work. (Memoisation fixes this one -- later.)\n");
    return 0;
}
