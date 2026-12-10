"""
29. Insertion Sort
==================
What it is : A sorting algorithm that builds the sorted list one element at
    a time, like sorting a hand of playing cards.
Why it matters: AKTU KCS-301/BCS-301, Unit 3 (Sorting). It is the fastest
    simple sort for small or nearly-sorted lists, and it is stable (equal
    elements keep their original order).
How it works: Take the next unsorted element (the "key") and slide it
    backwards through the sorted part, shifting bigger elements one step
    right, until the key finds its correct spot. Repeat for every element.
Time complexity: Best O(n) (already sorted), Average O(n^2),
    Worst O(n^2) (reverse sorted). Space: O(1) -- sorts in place.
    Stable: yes.
"""


def insertion_sort(arr):
    """Sort `arr` in place using insertion sort and return it."""
    n = len(arr)
    # Start from the second element: a single element is already "sorted".
    for i in range(1, n):
        key = arr[i]  # the card we are about to insert
        j = i - 1
        # Shift every element bigger than the key one step to the right,
        # making room for the key in the sorted part.
        while j >= 0 and arr[j] > key:
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = key  # place the key in the gap we opened
        print(f"  After inserting {key}: {arr}")
    return arr


if __name__ == "__main__":
    data = [64, 34, 25, 12, 22, 11, 90]
    print("Before sorting:", data)
    insertion_sort(data)
    print("After sorting: ", data)
