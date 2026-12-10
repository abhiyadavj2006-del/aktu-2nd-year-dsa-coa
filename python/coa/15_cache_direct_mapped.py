"""
15 - Direct-Mapped Cache (COA Unit 4)
=======================================
What is this?  A direct-mapped cache simulation: each memory block can
live in exactly ONE cache slot, decided by its address. We run an
address trace through it and count hits and misses.
Why it matters: AKTU Unit 4 - cache mapping is a core exam topic; direct
mapping is the simplest mapping, and the one every other mapping is
compared against.
How it works: Split the address into tag | index | offset. The index
picks the cache slot; the tag is stored there so we can tell whether the
slot holds OUR block or a different block that happens to share the slot.
Hit = same tag in that slot; miss = different tag (or empty slot).
"""

# Cache settings - kept small so the trace is easy to follow by hand.
# 16 bytes of cache, 4-byte blocks -> 4 cache lines (slots).
CACHE_LINES = 4
BLOCK_SIZE = 4


def split_address(address):
    """Split an address into (tag, index, offset).

    offset = which byte inside the block (needs log2(4) = 2 bits).
    index  = which cache line (needs log2(4) = 2 bits).
    tag    = everything left over (identifies the block).
    """
    offset = address % BLOCK_SIZE
    index = (address // BLOCK_SIZE) % CACHE_LINES
    tag = address // (BLOCK_SIZE * CACHE_LINES)
    return tag, index, offset


def run_trace(trace):
    """Run an address trace through the cache, printing hit/miss each time."""
    cache = [None] * CACHE_LINES   # each slot stores a tag, or None if empty
    hits = 0
    print(f"  Cache: {CACHE_LINES} lines, block size {BLOCK_SIZE} bytes")
    print(f"  {'Address':<9}{'Tag':<5}{'Index':<7}{'Offset':<8}{'Result':<8}Cache tags")
    for address in trace:
        tag, index, offset = split_address(address)
        if cache[index] is None:
            result = "MISS (empty)"
        elif cache[index] == tag:
            result = "HIT"
            hits += 1
        else:
            result = f"MISS (tag {cache[index]} evicted)"
        cache[index] = tag           # on a miss, the new block moves in
        print(f"  {address:<9}{tag:<5}{index:<7}{offset:<8}{result:<8}{cache}")
    misses = len(trace) - hits
    print(f"\n  Hits: {hits}, Misses: {misses}, "
          f"Hit rate: {hits / len(trace) * 100:.1f}%")
    return hits, misses


if __name__ == "__main__":
    print("=== Direct-Mapped Cache (COA Unit 4) ===\n")
    print("Rule: a block goes to exactly one line - line = (block number)")
    print("mod (number of lines). Two blocks sharing a line evict each other.\n")
    # Trace chosen so the pattern is visible: 0, 4, 8, 12 fill the cache,
    # 16 evicts 0 (same line), then 0 misses again.
    trace = [0, 4, 8, 12, 0, 4, 16, 0, 20, 4]
    print(f"Address trace: {trace}\n")
    run_trace(trace)
    print("\nKey idea: direct-mapped is simple and fast (one slot to check),")
    print("but blocks that share a line keep evicting each other - this is")
    print("called a conflict miss, and it is what associative caches fix.")
