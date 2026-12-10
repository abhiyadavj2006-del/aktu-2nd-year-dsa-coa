"""
09 - Time & Space Complexity Demo (AKTU KCS-301 / BCS-301, Unit 1)
------------------------------------------------------------------------------
WHAT:  Measure how the running time of five classic patterns grows as
       the input size n grows: O(1), O(log n), O(n), O(n log n), O(n^2).
WHY IT MATTERS: Big-O is the language of the whole subject. Exams ask
       "what is the time complexity of X?" for nearly every algorithm,
       and this demo makes the abstract growth rates visible and real.
HOW IT WORKS: We run a tiny job of each type on bigger and bigger n and
       time it with time.perf_counter(). Watch the O(n^2) column: when n
       doubles, its time roughly QUADRUPLES, while O(n) only doubles and
       O(log n) barely moves.
"""

import math
import time

# We use small, fixed workloads so the demo finishes quickly. 'n' is the
# size of the input; each function below does a different amount of work.


def constant_work(n):
    """O(1): same work no matter how big n is - just one step."""
    return n * n


def logarithmic_work(n):
    """O(log n): keep halving n until it reaches 1 (like binary search)."""
    steps = 0
    while n > 1:
        n //= 2
        steps += 1
    return steps


def linear_work(n):
    """O(n): touch every element once (like a simple loop or linear search)."""
    total = 0
    for i in range(n):
        total += i
    return total


def linearithmic_work(n):
    """O(n log n): n items, each doing log n work (like merge sort)."""
    total = 0
    steps = int(math.log2(n)) if n > 1 else 1
    for i in range(n):
        total += i * steps
    return total


def quadratic_work(n):
    """O(n^2): a loop inside a loop (like bubble sort's comparisons)."""
    total = 0
    for i in range(n):
        for j in range(n):
            total += i + j
    return total


def time_it(func, n, repeats=3):
    """Run func(n) a few times and return the fastest time in seconds."""
    best = float("inf")
    for _ in range(repeats):
        start = time.perf_counter()
        func(n)
        best = min(best, time.perf_counter() - start)
    return best


if __name__ == "__main__":
    print("=== Time Complexity: How Running Time Grows with n ===")
    print("n        O(1)      O(log n)   O(n)      O(n log n)  O(n^2)")
    print("-" * 70)
    for n in [1000, 2000, 4000, 8000]:
        t1 = time_it(constant_work, n)
        t2 = time_it(logarithmic_work, n)
        t3 = time_it(linear_work, n)
        t4 = time_it(linearithmic_work, n)
        t5 = time_it(quadratic_work, n)
        print(f"{n:<8} {t1:>8.6f}s {t2:>8.6f}s {t3:>8.6f}s {t4:>8.6f}s {t5:>8.6f}s")

    print("\nWhat to notice:")
    print("- O(1) and O(log n): almost no change as n grows 8x.")
    print("- O(n): time roughly doubles each time n doubles.")
    print("- O(n log n): grows a little faster than O(n).")
    print("- O(n^2): time roughly quadruples each time n doubles.")

    print("\nSpace complexity (extra memory used):")
    print("- O(1): a few variables only, e.g. iterative sum.")
    print("- O(n): one extra list of size n, e.g. merge sort's temp array.")
    print("- O(n) recursion depth: a recursive function that calls itself")
    print("  n times deep keeps n stack frames alive at once.")
