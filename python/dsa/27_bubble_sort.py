"""
27. Bubble Sort
===============
What it is : The simplest sorting algorithm -- it repeatedly compares
    neighbours and swaps them if they are in the wrong order.
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Sorting). It is the first
    sorting algorithm in the syllabus and a favourite short exam question.
How it works: In each "pass" we walk through the list comparing neighbours.
    The biggest unsorted value "bubbles up" to its correct place at the end.
    After n-1 passes the list is sorted. If a whole pass makes no swaps,
    the list is already sorted and we can stop early.
Time complexity: Best O(n) (already sorted, early stop), Average O(n^2),
    Worst O(n^2). Space: O(1) -- sorts in place.
"""


def bubble_sort(arr):
    """Sort `arr` in place using bubble sort and return it."""
    n = len(arr)
    # We need at most n-1 passes: after each pass one more element is fixed.
    for i in range(n - 1):
        swapped = False  # tracks whether this pass changed anything
        # Last i elements are already sorted, so we stop before them.
        for j in range(n - 1 - i):
            # Compare neighbours; swap if they are in the wrong order.
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
                swapped = True
        print(f"  After pass {i + 1}: {arr}")
        if not swapped:
            print("  No swaps this pass -- list is already sorted. Stopping early.")
            break
    return arr


if __name__ == "__main__":
    data = [64, 34, 25, 12, 22, 11, 90]
    print("Before sorting:", data)
    bubble_sort(data)
    print("After sorting: ", data)
