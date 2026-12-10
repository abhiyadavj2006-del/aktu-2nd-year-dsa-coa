"""
23 - Indexed Sequential Search (AKTU KCS-301 / BCS-301, Unit 3: Searching)
------------------------------------------------------------------------------
WHAT:  A search that sits BETWEEN linear search and binary search: build
       a small INDEX of "landmarks" in a SORTED list, jump to the right
       block, then linear-search only inside that block.
WHY IT MATTERS: A named syllabus topic in Unit 3, and a lovely idea:
       an index lets us skip whole chunks of the list instead of
       checking every element, while still working with simple blocks.
HOW IT WORKS: Split the sorted list into blocks (say, of size 3).
       The index stores the LAST value of each block. To find a target,
       scan the tiny index to find which block it must be in, then
       linear-search only that block. Fewer comparisons than plain
       linear search, and no need for binary search's halving.
"""

import math

# The list MUST be sorted for this to work - the index relies on order.


def build_index(arr, block_size):
    """Build the index: one entry per block, holding the block's last
    value and the index where the block starts."""
    index = []
    for start in range(0, len(arr), block_size):
        end = min(start + block_size, len(arr))
        index.append((arr[end - 1], start))   # (last value, start index)
    return index


def indexed_sequential_search(arr, target, block_size=3):
    """Return (index, comparisons). Index is -1 when absent.
    Time: roughly O(sqrt(n)) with a good block size."""
    index = build_index(arr, block_size)
    comparisons = 0

    # Step 1: scan the INDEX (small!) to find the right block.
    block_start = 0
    for last_value, start in index:
        comparisons += 1
        if target <= last_value:
            block_start = start
            break
    else:
        # Target is bigger than every block's last value: check the
        # final block (or conclude it is absent if it is past the end).
        block_start = index[-1][1] if index else 0

    # Step 2: linear-search ONLY inside that one block.
    block_end = min(block_start + block_size, len(arr))
    for i in range(block_start, block_end):
        comparisons += 1
        if arr[i] == target:
            return i, comparisons
        if arr[i] > target:
            break                        # sorted list: no point looking on
    return -1, comparisons


if __name__ == "__main__":
    print("=== Indexed Sequential Search ===")
    arr = [2, 5, 7, 11, 15, 18, 21, 26, 30, 34, 39, 44]
    print("Sorted array:", arr)
    block_size = 3
    print(f"Block size {block_size} -> index of block last-values:")
    print("  ", build_index(arr, block_size))

    for target in [18, 2, 44, 20]:
        index, comparisons = indexed_sequential_search(arr, target, block_size)
        if index != -1:
            print(f"  {target} found at index {index} "
                  f"after {comparisons} comparison(s).")
        else:
            print(f"  {target} not found after {comparisons} comparison(s).")

    print("\nComparison with plain linear search for target 44:")
    linear_count = 0
    for value in arr:
        linear_count += 1
        if value == 44:
            break
    print(f"  Linear search: {linear_count} comparisons (checks everything).")
    _, indexed_count = indexed_sequential_search(arr, 44, block_size)
    print(f"  Indexed search: {indexed_count} comparisons (skips whole blocks).")
