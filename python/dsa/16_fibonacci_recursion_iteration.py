"""
16 - Fibonacci: Recursion vs Iteration (AKTU KCS-301 / BCS-301, Unit 2)
------------------------------------------------------------------------------
WHAT:  Compute Fibonacci numbers two ways - by recursion and by a loop -
       and compare how fast each one is.
WHY IT MATTERS: Fibonacci is the classic example of recursion that LOOKS
       elegant but is SLOW. Exams ask for both versions and their time
       complexity - this file shows the difference with real timings.
HOW IT WORKS: Recursion: fib(n) = fib(n-1) + fib(n-2), with fib(0)=0
       and fib(1)=1. The problem is it recomputes the same values over
       and over (exponential, O(2^n)). Iteration: keep just the last
       two numbers and walk forward - each value computed once, O(n).
"""

import time

# The sequence: 0, 1, 1, 2, 3, 5, 8, 13, 21, 34, ...


def fib_recursive(n):
    """Fibonacci by recursion. Time: O(2^n) - very slow for large n,
    because fib(5) recomputes fib(3), fib(2), ... many times over."""
    if n == 0:
        return 0
    if n == 1:
        return 1
    return fib_recursive(n - 1) + fib_recursive(n - 2)


def fib_iterative(n):
    """Fibonacci by iteration. Time: O(n), space: O(1).
    Just remember the previous two numbers and walk forward."""
    if n == 0:
        return 0
    if n == 1:
        return 1
    previous, current = 0, 1            # fib(0) and fib(1)
    for _ in range(2, n + 1):           # build up to fib(n), one step at a time
        previous, current = current, previous + current
    return current


def time_it(func, n):
    """Return (answer, seconds taken) for func(n)."""
    start = time.perf_counter()
    result = func(n)
    return result, time.perf_counter() - start


if __name__ == "__main__":
    print("=== Fibonacci: Recursion vs Iteration ===")
    print("First 11 Fibonacci numbers (both methods agree):")
    for n in range(11):
        print(f"  fib({n}) = {fib_recursive(n)} (recursion) / "
              f"{fib_iterative(n)} (iteration)")

    print("\nSpeed comparison (same answer, very different time):")
    print(" n    recursion time    iteration time")
    print("---------------------------------------")
    for n in [10, 20, 25, 30]:
        _, t_rec = time_it(fib_recursive, n)
        _, t_itr = time_it(fib_iterative, n)
        print(f" {n:<4} {t_rec:>10.6f}s      {t_itr:>10.6f}s")

    # Iteration handles n = 100 easily; recursion would take far too long.
    print("\nIteration can go much further - fib(100) =", fib_iterative(100))
    print("(Recursion for n=100 would take longer than the age of the universe.)")
