"""
32. Heap Sort
=============
What it is : A sorting algorithm that uses a "heap" -- a special binary
    tree stored in a list, where every parent is bigger than its children
    (a max-heap).
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Sorting). It always runs in
    O(n log n) and sorts in place, so it is the safe choice when you cannot
    afford quick sort's worst case.
How it works: (1) Build a max-heap from the list, so the biggest element
    sits at the top (index 0). (2) Swap that biggest element to the end of
    the list, shrink the heap by one, and fix the heap again ("heapify").
    Repeat until the heap is empty -- the list ends up sorted.
Time complexity: Best O(n log n), Average O(n log n), Worst O(n log n).
    Space: O(1) -- sorts in place. Not stable.
"""


def heapify(arr, n, i):
    """Fix the heap property for the subtree rooted at index `i`.

    Assumes the left and right subtrees are already heaps. `n` is the size
    of the heap part of the list (elements after n are already sorted).
    """
    largest = i            # assume the parent is the biggest for now
    left = 2 * i + 1       # left child index in a list-stored heap
    right = 2 * i + 2      # right child index

    # If the left child exists and is bigger than the parent, it wins.
    if left < n and arr[left] > arr[largest]:
        largest = left
    # Same check for the right child.
    if right < n and arr[right] > arr[largest]:
        largest = right

    # If the biggest is not the parent, swap and fix the subtree below.
    if largest != i:
        arr[i], arr[largest] = arr[largest], arr[i]
        heapify(arr, n, largest)


def heap_sort(arr):
    """Sort `arr` in place using heap sort and return it."""
    n = len(arr)

    # Step 1: build the max-heap. Start from the last parent and work up.
    for i in range(n // 2 - 1, -1, -1):
        heapify(arr, n, i)
    print("  Max-heap built:", arr)

    # Step 2: repeatedly take the biggest element (index 0) to the end.
    for end in range(n - 1, 0, -1):
        arr[0], arr[end] = arr[end], arr[0]  # biggest goes to its final place
        heapify(arr, end, 0)                 # fix the smaller heap
        print(f"  After placing {arr[end]}: {arr}")
    return arr


if __name__ == "__main__":
    data = [64, 34, 25, 12, 22, 11, 90]
    print("Before sorting:", data)
    heap_sort(data)
    print("After sorting: ", data)
