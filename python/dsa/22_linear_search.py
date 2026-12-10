"""
22 - Linear Search (AKTU KCS-301 / BCS-301, Unit 3: Searching)
------------------------------------------------------------------------------
WHAT:  Find a value in a list by checking elements one by one, from
       the first to the last, counting how many comparisons it takes.
WHY IT MATTERS: The simplest search there is, and the first one in
       Unit 3. It works on ANY list - sorted or not - which is exactly
       why it is also the slowest. Every other search is compared
       against it.
HOW IT WORKS: Start at index 0. Compare each element with the target.
       If it matches, stop and report the index. If we reach the end
       without a match, the value is not there. Best case O(1) (first
       element), worst case O(n) (last element or absent).
"""

# Linear search = walk the list from the start, checking each element.


def linear_search(arr, target):
    """Return (index, comparisons). Index is -1 when the target is absent.
    Time: O(n)."""
    comparisons = 0
    for index, value in enumerate(arr):
        comparisons += 1               # one comparison per element checked
        if value == target:
            return index, comparisons
    return -1, comparisons


if __name__ == "__main__":
    print("=== Linear Search ===")
    arr = [34, 7, 23, 32, 5, 62, 32, 2]
    print("Array (unsorted - linear search does not mind):", arr)

    for target in [23, 34, 2, 99]:
        index, comparisons = linear_search(arr, target)
        if index != -1:
            print(f"  {target} found at index {index} "
                  f"after {comparisons} comparison(s).")
        else:
            print(f"  {target} not found after {comparisons} "
                  f"comparison(s) (whole array checked).")

    print("\nWhy it is slow: to find the LAST element we check all 8 items;")
    print("to prove 99 is absent we also check all 8. That is O(n).")
    print("Best case: the target is first (1 comparison).")
    print("Worst case: the target is last or absent (n comparisons).")
