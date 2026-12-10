/*
 * 09 - Time & Space Complexity Demo (Measured Timings)
 * ----------------------------------------------------
 * What is this?  A hands-on feel for Big-O: we run a tiny piece of
 * work that costs O(1), O(log n), O(n), O(n log n) and O(n^2) steps,
 * on bigger and bigger n, and time each one with a stopwatch.
 * Why it matters: AKTU KCS-301 / BCS-301, Unit 1 (Time & Space
 * Complexity). Big-O is the language of the whole subject -- exams
 * ask you to compare growth rates, not just name them.
 * How it works: for each n we do the five workloads and print the
 * time in milliseconds. Watch O(n^2) explode while O(log n) barely
 * moves. The `volatile` sink stops the compiler from deleting the
 * "useless" loops we are timing.
 *
 * Time complexity: the point of the demo -- see the output table.
 * Only standard library headers are used. No user input.
 */
#include <stdio.h>
#include <time.h>

/* A place to store loop results so the compiler cannot optimise
   the timed loops away. `volatile` means "really do this work". */
static volatile long sink;

/* O(1): one step, no matter how big n is. */
double time_o1(long n) {
    clock_t start = clock();
    sink = n * 2 + 1;              /* a single calculation */
    return (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
}

/* O(log n): halve the problem each step (like binary search). */
double time_ologn(long n) {
    clock_t start = clock();
    long x = n, s = 0;
    while (x > 1) {
        s += x % 7;
        x = x / 2;                 /* problem halves every step */
    }
    sink = s;
    return (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
}

/* O(n): one pass over n items. */
double time_on(long n) {
    clock_t start = clock();
    long i, s = 0;
    for (i = 0; i < n; i++) {
        s += i % 7;
    }
    sink = s;
    return (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
}

/* O(n log n): n items, log n work each (like merge sort). */
double time_onlogn(long n) {
    clock_t start = clock();
    long i, j, s = 0;
    long steps = 0, tmp = n;
    /* log2(n): how many times can we halve n before reaching 1? */
    while (tmp > 1) {
        steps++;
        tmp = tmp / 2;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < steps; j++) {
            s += (i + j) % 7;
        }
    }
    sink = s;
    return (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
}

/* O(n^2): a nested loop -- n items, n work each (like bubble sort). */
double time_on2(long n) {
    clock_t start = clock();
    long i, j, s = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            s += (i + j) % 7;
        }
    }
    sink = s;
    return (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
}

int main(void) {
    /* n values grow x10 each time, so the growth pattern is easy to see. */
    long sizes[] = {1000, 10000, 100000};
    int k, count = 3;

    printf("=== 09 - Time Complexity Demo (Unit 1) ===\n\n");
    printf("Times are in milliseconds (measured with clock()).\n");
    printf("Small numbers may read 0.00 -- that just means \"too fast\n"
           "to measure at this size\", which is itself the lesson.\n\n");
    printf("%10s %10s %10s %10s %10s %10s\n",
           "n", "O(1)", "O(log n)", "O(n)", "O(n log n)", "O(n^2)");
    printf("----------------------------------------------------------------\n");

    for (k = 0; k < count; k++) {
        long n = sizes[k];
        /* Keep the O(n^2) run small enough to finish quickly. */
        long n2 = n > 10000 ? 10000 : n;
        printf("%10ld %10.2f %10.2f %10.2f %10.2f %10.2f%s\n",
               n,
               time_o1(n),
               time_ologn(n),
               time_on(n),
               time_onlogn(n),
               time_on2(n2),
               n > 10000 ? "  (n^2 run at n=10000)" : "");
    }

    printf("\nWhat to notice:\n"
           "  * O(1) and O(log n): barely change as n grows x100.\n"
           "  * O(n): grows x100 when n grows x100 -- it just keeps pace.\n"
           "  * O(n log n): grows a little faster than O(n).\n"
           "  * O(n^2): grows x100 when n grows only x10 -- it explodes.\n"
           "Space complexity is the same idea for memory: an array of\n"
           "n ints needs O(n) space; a few variables need O(1) space.\n");
    return 0;
}
