"""
31. Quick Sort
==============
What it is : A divide-and-conquer sorting algorithm built around a "pivot":
    put the pivot in its final place, with smaller elements on its left and
    bigger elements on its right, then sort both sides the same way.
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Sorting). In practice it is
    usually the fastest general-purpose sort, and its partition step is a
    very common exam/viva question.
How it works: Pick a pivot (here, the last element). "Partition" the list so
    everything smaller than the pivot comes before it and everything bigger
    comes after it. Then quick-sort the left part and the right part.
Time complexity: Best O(n log n), Average O(n log n),
    Worst O(n^2) -- happens when the pivot is always the smallest/largest
    (e.g. an already-sorted list with the last element as pivot).
    Space: O(log n) for the recursion stack. Not stable.
"""


def partition(arr, low, high):
    """Rearrange arr[low..high] around the pivot (last element).

    Returns the final index of the pivot. Everything left of it is smaller,
    everything right of it is bigger.
    """
    pivot = arr[high]
    # `i` marks the boundary: elements up to i are smaller than the pivot.
    i = low - 1
    for j in range(low, high):
        if arr[j] < pivot:
            i += 1
            arr[i], arr[j] = arr[j], arr[i]
    # Put the pivot just after the last smaller element.
    arr[i + 1], arr[high] = arr[high], arr[i + 1]
    return i + 1


def quick_sort(arr, low, high):
    """Sort arr[low..high] in place using quick sort."""
    if low < high:
        # Partition and get the pivot's final position.
        pivot_index = partition(arr, low, high)
        # Sort the two parts on either side of the pivot (recursion).
        quick_sort(arr, low, pivot_index - 1)
        quick_sort(arr, pivot_index + 1, high)


if __name__ == "__main__":
    data = [64, 34, 25, 12, 22, 11, 90]
    print("Before sorting:", data)
    quick_sort(data, 0, len(data) - 1)
    print("After sorting: ", data)
