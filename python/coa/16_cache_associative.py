"""
16 - Fully Associative Cache (COA Unit 4)
===========================================
What is this?  A fully associative cache simulation: a memory block can
live in ANY cache slot - there is no fixed index, so no conflict misses.
Why it matters: AKTU Unit 4 - fully associative mapping is the opposite
extreme from direct mapping (file 15); exams ask you to compare the two.
How it works: The address has only a tag and an offset (no index). On
every access the cache searches ALL slots at once for the tag. A hit
means the tag is somewhere in the cache; a miss means it is nowhere.
"""

# Cache settings: 4 lines, 4-byte blocks - same size as file 15, so the
# two results can be compared fairly.
CACHE_LINES = 4
BLOCK_SIZE = 4


def split_address(address):
    """Split an address into (tag, offset). There is no index here -
    any block can go in any line, so the whole block number is the tag."""
    offset = address % BLOCK_SIZE
    tag = address // BLOCK_SIZE
    return tag, offset


def run_trace(trace):
    """Run an address trace through the cache, printing hit/miss each time."""
    cache = [None] * CACHE_LINES   # each slot stores a tag, or None if empty
    hits = 0
    print(f"  Cache: {CACHE_LINES} lines, block size {BLOCK_SIZE} bytes")
    print(f"  {'Address':<9}{'Tag':<5}{'Result':<18}Cache tags")
    for address in trace:
        tag, offset = split_address(address)
        if tag in cache:
            result = "HIT"
            hits += 1
            # A hit does not move the block (no replacement policy here;
            # file 18 compares LRU and FIFO for that job).
        elif None in cache:
            result = "MISS (empty slot)"
            cache[cache.index(None)] = tag   # fill the first empty slot
        else:
            result = "MISS (full - replace line 0)"
            cache[0] = tag                   # cache full: replace line 0
        print(f"  {address:<9}{tag:<5}{result:<18}{cache}")
    misses = len(trace) - hits
    print(f"\n  Hits: {hits}, Misses: {misses}, "
          f"Hit rate: {hits / len(trace) * 100:.1f}%")
    return hits, misses


if __name__ == "__main__":
    print("=== Fully Associative Cache (COA Unit 4) ===\n")
    print("Rule: a block can go in ANY line, so the cache searches every")
    print("line for the tag. No two blocks ever fight over one line.\n")
    # Same trace as file 15, so you can compare the hit rates directly.
    trace = [0, 4, 8, 12, 0, 4, 16, 0, 20, 4]
    print(f"Address trace: {trace}\n")
    run_trace(trace)
    print("\nKey idea: fully associative kills conflict misses - but every")
    print("access must compare the tag against ALL lines at once, which")
    print("needs expensive parallel hardware. That is why real caches use")
    print("set-associative mapping (file 17): a compromise between the two.")
