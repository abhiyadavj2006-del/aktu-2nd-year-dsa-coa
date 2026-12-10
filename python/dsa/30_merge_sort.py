"""
30. Merge Sort
==============
What it is : A divide-and-conquer sorting algorithm: split the list in half
    again and again until each piece has one element, then merge the pieces
    back together in sorted order.
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Sorting). It is guaranteed
    O(n log n) in every case and is stable -- the standard "efficient sort"
    asked about in exams.
How it works: (1) Divide: split the list into two halves. (2) Conquer:
    sort each half the same way (recursion). (3) Combine: merge the two
    sorted halves by always picking the smaller front element.
Time complexity: Best O(n log n), Average O(n log n), Worst O(n log n).
    Space: O(n) extra -- merging needs a temporary list. Stable: yes.
"""


def merge(left, right):
    """Merge two already-sorted lists into one sorted list."""
    result = []
    i = j = 0
    # Pick the smaller front element from either list, one at a time.
    while i < len(left) and j < len(right):
        if left[i] <= right[j]:
            result.append(left[i])
            i += 1
        else:
            result.append(right[j])
            j += 1
    # One list may still have leftovers; they are already sorted, so
    # just copy them to the end.
    result.extend(left[i:])
    result.extend(right[j:])
    return result


def merge_sort(arr):
    """Return a NEW sorted list using merge sort (original is unchanged)."""
    # A list of 0 or 1 elements is already sorted -- this is the base case
    # that stops the recursion.
    if len(arr) <= 1:
        return arr
    mid = len(arr) // 2
    left = merge_sort(arr[:mid])   # sort the left half
    right = merge_sort(arr[mid:])  # sort the right half
    return merge(left, right)      # merge the two sorted halves


if __name__ == "__main__":
    data = [64, 34, 25, 12, 22, 11, 90]
    print("Before sorting:", data)
    sorted_data = merge_sort(data)
    print("After sorting: ", sorted_data)
    print("Original list unchanged:", data)
