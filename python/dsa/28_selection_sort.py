"""
28. Selection Sort
==================
What it is : A simple sorting algorithm that repeatedly picks the smallest
    remaining element and puts it in its final place.
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Sorting). Easy to understand
    and to trace by hand -- a common viva/exam question.
How it works: Divide the list into a sorted part (left) and unsorted part
    (right). In each step, find the smallest value in the unsorted part and
    swap it with the first element of the unsorted part. After n-1 steps
    the list is sorted.
Time complexity: Best O(n^2), Average O(n^2), Worst O(n^2) -- it always
    scans the whole unsorted part, even if the list is already sorted.
    Space: O(1) -- sorts in place. Number of swaps is small: at most n-1.
"""


def selection_sort(arr):
    """Sort `arr` in place using selection sort and return it."""
    n = len(arr)
    for i in range(n - 1):
        # Assume the first unsorted element is the smallest for now.
        min_index = i
        # Scan the rest of the unsorted part for a smaller value.
        for j in range(i + 1, n):
            if arr[j] < arr[min_index]:
                min_index = j
        # Put the smallest value found into position i.
        if min_index != i:
            arr[i], arr[min_index] = arr[min_index], arr[i]
        print(f"  After step {i + 1} (placed {arr[i]}): {arr}")
    return arr


if __name__ == "__main__":
    data = [64, 34, 25, 12, 22, 11, 90]
    print("Before sorting:", data)
    selection_sort(data)
    print("After sorting: ", data)
