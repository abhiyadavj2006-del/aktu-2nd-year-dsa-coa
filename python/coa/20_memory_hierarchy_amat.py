"""
20 - Average Memory Access Time, AMAT (COA Unit 4)
====================================================
What is this?  Calculates AMAT - the average time one memory access
really takes once cache hits and misses are counted - for one cache
level, then for two levels (L1 + L2 + main memory).
Why it matters: AKTU Unit 4 - AMAT is THE formula for judging a memory
hierarchy in exams: AMAT = hit time + miss rate x miss penalty.
How it works: A hit costs only the cache time. A miss costs the cache
time PLUS the penalty of going to the next level. With two levels, a
miss in L1 goes to L2, and a miss in L2 goes to main memory.
"""

# Times are in nanoseconds (ns). These are typical textbook values -
# the exact numbers matter less than the formula.
L1_HIT_TIME = 1       # L1 cache: 1 ns
L2_HIT_TIME = 10      # L2 cache: 10 ns
MEMORY_TIME = 100     # main memory: 100 ns


def amat_one_level(hit_time, miss_rate, miss_penalty):
    """AMAT with one cache level:
    AMAT = hit time + miss rate x miss penalty.
    A hit costs hit_time; a miss costs hit_time + miss_penalty, so the
    average is hit_time + (fraction of misses) x miss_penalty."""
    return hit_time + miss_rate * miss_penalty


def amat_two_levels(l1_miss_rate, l2_miss_rate):
    """AMAT with two cache levels (L1 -> L2 -> main memory):
    AMAT = L1 hit time + L1 miss rate x (L2 hit time
           + L2 miss rate x memory time).
    The L1 miss penalty is itself the AMAT of the L2 level."""
    l2_amat = amat_one_level(L2_HIT_TIME, l2_miss_rate, MEMORY_TIME)
    return L1_HIT_TIME + l1_miss_rate * l2_amat, l2_amat


def show_one_level(miss_rate):
    """Show AMAT for one cache level at a given miss rate."""
    amat = amat_one_level(L1_HIT_TIME, miss_rate, MEMORY_TIME)
    print(f"  Miss rate {miss_rate * 100:>4.0f}%: "
          f"AMAT = {L1_HIT_TIME} + {miss_rate} x {MEMORY_TIME} = {amat:.1f} ns")


if __name__ == "__main__":
    print("=== Average Memory Access Time - AMAT (COA Unit 4) ===\n")
    print("Formula: AMAT = hit time + miss rate x miss penalty\n")
    print("One level (L1 cache, hit 1 ns, memory 100 ns):")
    for miss_rate in [0.02, 0.05, 0.10, 0.20]:
        show_one_level(miss_rate)
    print("\nTwo levels (L1 1 ns, L2 10 ns, memory 100 ns):")
    for l1_miss, l2_miss in [(0.05, 0.20), (0.10, 0.30), (0.02, 0.10)]:
        amat, l2_amat = amat_two_levels(l1_miss, l2_miss)
        print(f"  L1 miss {l1_miss * 100:.0f}%, L2 miss {l2_miss * 100:.0f}%: "
              f"L2 AMAT = {l2_amat:.1f} ns, total AMAT = {amat:.1f} ns")
    print("\nKey idea: a small rise in miss rate hurts a lot, because every")
    print("miss pays the full penalty. That is why bigger caches and better")
    print("replacement policies (file 18) matter - they cut the miss rate,")
    print("and the miss rate is multiplied by the (large) penalty.")
