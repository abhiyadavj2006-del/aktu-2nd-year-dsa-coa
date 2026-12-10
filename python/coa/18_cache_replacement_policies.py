"""
18 - Cache Replacement Policies: LRU vs FIFO (COA Unit 4)
===========================================================
What is this?  The same address trace run through the same cache twice -
once evicting the Least Recently Used block (LRU), once evicting the
First In, First Out block (FIFO) - then comparing the hit rates.
Why it matters: AKTU Unit 4 - when a cache set is full, SOMETHING must
be evicted; LRU vs FIFO is the standard exam comparison.
How it works: Each cache line remembers its order. LRU evicts the line
that has not been used for the longest (a hit refreshes a line's age).
FIFO evicts the line that arrived first (a hit changes nothing).
"""

# A small fully associative cache (4 lines) so replacement is the only
# difference between the two runs - mapping cannot affect the result.
CACHE_LINES = 4
TRACE = [0, 4, 8, 12, 0, 4, 16, 0, 20, 4, 8, 24, 0, 4]


def run_lru(trace):
    """LRU: on a miss with a full cache, evict the block that was used
    least recently. A hit moves that block to the 'most recent' end."""
    cache = []          # ordered oldest-used -> most-recently-used
    hits = 0
    print("  LRU  (evict least recently used):")
    for address in trace:
        block = address // 4        # block number (4-byte blocks)
        if block in cache:
            hits += 1
            cache.remove(block)     # hit: refresh - move to the newest end
            cache.append(block)
            result = "HIT"
        elif len(cache) < CACHE_LINES:
            cache.append(block)
            result = "MISS (empty slot)"
        else:
            evicted = cache.pop(0)  # evict the oldest-used (front of list)
            cache.append(block)
            result = f"MISS (evict {evicted})"
        print(f"    address {address:<3} block {block:<3} {result:<20} cache {cache}")
    return hits


def run_fifo(trace):
    """FIFO: on a miss with a full cache, evict the block that arrived
    first. A hit changes nothing - age is decided by arrival only."""
    cache = []          # ordered by arrival: oldest arrival first
    hits = 0
    print("  FIFO (evict first in, first out):")
    for address in trace:
        block = address // 4
        if block in cache:
            hits += 1
            result = "HIT"
        elif len(cache) < CACHE_LINES:
            cache.append(block)
            result = "MISS (empty slot)"
        else:
            evicted = cache.pop(0)  # evict the earliest arrival
            cache.append(block)
            result = f"MISS (evict {evicted})"
        print(f"    address {address:<3} block {block:<3} {result:<20} cache {cache}")
    return hits


if __name__ == "__main__":
    print("=== Cache Replacement: LRU vs FIFO (COA Unit 4) ===\n")
    print(f"Cache: {CACHE_LINES} lines (fully associative), trace: {TRACE}\n")
    lru_hits = run_lru(TRACE)
    print(f"  LRU  hits: {lru_hits}/{len(TRACE)} "
          f"= {lru_hits / len(TRACE) * 100:.1f}%\n")
    fifo_hits = run_fifo(TRACE)
    print(f"  FIFO hits: {fifo_hits}/{len(TRACE)} "
          f"= {fifo_hits / len(TRACE) * 100:.1f}%\n")
    print("Key idea: LRU usually wins because programs reuse what they just")
    print("used (temporal locality) - but LRU needs extra hardware to track")
    print("usage order, while FIFO only needs a simple counter.")
