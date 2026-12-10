"""
24 - Binary Search (AKTU KCS-301 / BCS-301, Unit 3: Searching)
------------------------------------------------------------------------------
WHAT:  Find a value in a SORTED list by repeatedly halving the search
       range - iterative version and recursive version.
WHY IT MATTERS: The most important search algorithm in the syllabus.
       It turns a million-element search into about 20 comparisons.
       Exams ask for the algorithm, the trace, and why the list MUST
       be sorted.
HOW IT WORKS: Look at the MIDDLE element. If it is the target, done.
       If the target is smaller, it can only be in the LEFT half;
       if bigger, only in the RIGHT half. Throw away the wrong half
       and repeat. Each step halves the range, so it takes O(log n)
       steps. The recursive version does the same with function calls.
"""

# Binary search ONLY works on a SORTED list. On an unsorted list it
# can wrongly report "not found" - see the demo at the bottom.


def binary_search_iterative(arr, target):
    """Iterative binary search. Returns (index, comparisons).
    Time: O(log n)."""
    low, high = 0, len(arr) - 1
    comparisons = 0
    while low <= high:
        mid = (low + high) // 2        # middle of the current range
        comparisons += 1
        if arr[mid] == target:
            return mid, comparisons
        elif target < arr[mid]:
            high = mid - 1             # target must be in the left half
        else:
            low = mid + 1              # target must be in the right half
    return -1, comparisons


def binary_search_recursive(arr, target, low, high, comparisons=0):
    """Recursive binary search. Returns (index, comparisons).
    Time: O(log n), space: O(log n) for the call stack."""
    if low > high:
        return -1, comparisons          # range is empty: not found
    mid = (low + high) // 2
    comparisons += 1
    if arr[mid] == target:
        return mid, comparisons
    elif target < arr[mid]:
        return binary_search_recursive(arr, target, low, mid - 1, comparisons)
    else:
        return binary_search_recursive(arr, target, mid + 1, high, comparisons)


if __name__ == "__main__":
    print("=== Binary Search (list must be sorted) ===")
    arr = [2, 5, 7, 11, 15, 18, 21, 26, 30, 34, 39, 44]
    print("Sorted array:", arr)

    for target in [18, 2, 44, 20]:
        index, count = binary_search_iterative(arr, target)
        r_index, r_count = binary_search_recursive(arr, target, 0, len(arr) - 1)
        if index != -1:
            print(f"  {target}: iterative -> index {index} ({count} comparisons),"
                  f" recursive -> index {r_index} ({r_count} comparisons).")
        else:
            print(f"  {target}: not found "
                  f"({count} comparisons either way).")

    print("\nTrace of the search for 18:")
    print("  Range [0..11], mid=5 (value 18) -> found in 1 step!")
    print("Trace of the search for 20:")
    print("  mid=5 (18) -> 20 is bigger, go right: [6..11]")
    print("  mid=8 (30) -> 20 is smaller, go left: [6..7]")
    print("  mid=6 (21) -> 20 is smaller, go left: [6..5] -> empty, not found.")

    print("\nWhy it is fast: 12 items need at most 4 comparisons;")
    print("1,000,000 items need at most 20 (2^20 is about a million).")

    unsorted = [34, 7, 23, 32, 5, 62, 32, 2]
    index, _ = binary_search_iterative(unsorted, 7)
    print("\nWarning: on the UNSORTED list", unsorted)
    print(f"  binary search for 7 returns index {index} - WRONG!")
    print("  (7 is actually at index 1. Sort first, then binary search.)")
