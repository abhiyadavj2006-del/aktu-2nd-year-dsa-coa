"""
17 - Set-Associative Cache (COA Unit 4)
=========================================
What is this?  A 2-way set-associative cache simulation - the compromise
between direct-mapped (file 15) and fully associative (file 16) that
real processors actually use.
Why it matters: AKTU Unit 4 - set-associative mapping is the most
important cache organisation for exams and for real hardware.
How it works: The cache is split into SETS; each set holds 2 lines
(2-way). The address index picks the SET, and the block can go in
either line of that set. A hit means the tag is in either line of the set.
"""

# Cache settings: 4 lines split into 2 sets of 2 lines each ("2-way").
SETS = 2
WAYS = 2
BLOCK_SIZE = 4


def split_address(address):
    """Split an address into (tag, set index, offset).

    offset = byte inside the block (2 bits for 4-byte blocks).
    set    = which set (1 bit for 2 sets).
    tag    = everything left over.
    """
    offset = address % BLOCK_SIZE
    set_index = (address // BLOCK_SIZE) % SETS
    tag = address // (BLOCK_SIZE * SETS)
    return tag, set_index, offset


def run_trace(trace):
    """Run an address trace through the cache, printing hit/miss each time."""
    # cache[set] = list of tags in that set (up to WAYS tags).
    cache = [[] for _ in range(SETS)]
    hits = 0
    print(f"  Cache: {SETS} sets x {WAYS} ways, block size {BLOCK_SIZE} bytes")
    print(f"  {'Address':<9}{'Tag':<5}{'Set':<5}{'Result':<22}Cache sets")
    for address in trace:
        tag, set_index, offset = split_address(address)
        lines = cache[set_index]
        if tag in lines:
            result = "HIT"
            hits += 1
        elif len(lines) < WAYS:
            result = "MISS (empty way)"
            lines.append(tag)        # fill a free way in this set
        else:
            result = f"MISS (set full - evict {lines[0]})"
            lines.pop(0)             # simple replacement: evict the oldest
            lines.append(tag)
        print(f"  {address:<9}{tag:<5}{set_index:<5}{result:<22}{cache}")
    misses = len(trace) - hits
    print(f"\n  Hits: {hits}, Misses: {misses}, "
          f"Hit rate: {hits / len(trace) * 100:.1f}%")
    return hits, misses


if __name__ == "__main__":
    print("=== 2-Way Set-Associative Cache (COA Unit 4) ===\n")
    print("Rule: the index picks a SET; the block can live in EITHER line")
    print("of that set. Two blocks sharing a set no longer evict each other")
    print("straight away - the set has room for both.\n")
    # Same trace as files 15 and 16, so all three hit rates can be compared.
    trace = [0, 4, 8, 12, 0, 4, 16, 0, 20, 4]
    print(f"Address trace: {trace}\n")
    run_trace(trace)
    print("\nKey idea: set-associative is the middle ground - fewer conflict")
    print("misses than direct-mapped, cheaper hardware than fully")
    print("associative. More ways = fewer conflicts, but more comparators.")
