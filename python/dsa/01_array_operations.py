"""
01 - Array Operations (AKTU KCS-301 / BCS-301, Unit 1: Introduction & Arrays)
------------------------------------------------------------------------------
WHAT:  Insert, delete, search, traverse and display elements of an array
       (in Python, an "array" here is just a list).
WHY IT MATTERS: Arrays are the very first data structure in the syllabus and
       in almost every exam. Every other structure (stack, queue, list) is
       built on the same ideas: put something in, take something out, find
       something, and walk through everything.
HOW IT WORKS: A list stores items one after another. Inserting or deleting
       in the middle shifts the items after it (that is why it costs O(n));
       searching walks through items one by one (O(n)); reading by index is
       instant (O(1)).
"""

# An array = a list of values stored in order, each with a position (index).
# Indexing starts at 0, so arr[0] is the first element.


def display(arr):
    """Traverse the array and print every element. Time: O(n)."""
    if not arr:
        print("Array is empty.")
        return
    print("Array:", end=" ")
    for item in arr:          # visit each element, one by one
        print(item, end=" ")
    print()


def insert(arr, position, value):
    """Insert 'value' at 'position', shifting later elements right. O(n)."""
    if position < 0 or position > len(arr):
        print(f"Cannot insert at position {position} (valid: 0 to {len(arr)}).")
        return arr
    arr.insert(position, value)
    print(f"Inserted {value} at position {position}.")
    return arr


def delete(arr, value):
    """Delete the first occurrence of 'value'. O(n)."""
    if value not in arr:
        print(f"{value} not found, nothing to delete.")
        return arr
    arr.remove(value)
    print(f"Deleted {value}.")
    return arr


def search(arr, value):
    """Linear search: check each element until a match is found. O(n)."""
    for index, item in enumerate(arr):
        if item == value:
            print(f"{value} found at index {index}.")
            return index
    print(f"{value} not found in the array.")
    return -1


if __name__ == "__main__":
    print("=== Array Operations ===")
    arr = [10, 20, 30, 40, 50]
    print("Starting array:")
    display(arr)

    insert(arr, 2, 25)        # 25 goes between 20 and 30
    display(arr)

    insert(arr, 0, 5)         # 5 goes at the very start
    display(arr)

    delete(arr, 30)           # remove 30
    display(arr)

    delete(arr, 99)           # not present, nothing happens
    search(arr, 40)           # found
    search(arr, 99)           # not found

    # Direct access by index is instant - no walking needed.
    print("Element at index 3:", arr[3])
    print("Total elements:", len(arr))
