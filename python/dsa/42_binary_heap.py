"""
42. Binary Heap (Min-Heap and Max-Heap)
=========================================
What it is : A complete binary tree stored in a list, with one rule: in a
    min-heap every parent is SMALLER than its children (so the smallest
    element is always at the top); in a max-heap every parent is BIGGER
    (so the biggest element is always at the top).
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). Heaps power priority
    queues, heap sort, and Dijkstra's algorithm -- and they are the reason
    the "biggest/smallest element" is always instantly available.
How it works: Insert adds the new value at the end and "bubbles it up"
    while it breaks the heap rule. Extract removes the top element, moves
    the last element to the top, and "bubbles it down" until the rule
    holds again. Heapify turns any list into a heap in O(n).
Time complexity: Insert O(log n), extract O(log n), peek at top O(1),
    heapify O(n), heap sort O(n log n). Space: O(n) for the list.
    Python's built-in `heapq` module is a min-heap; here we build both
    kinds from scratch so the mechanics are visible.
"""


class BinaryHeap:
    """A binary heap stored in a list. Set `is_min=True` for a min-heap
    (smallest on top) or False for a max-heap (biggest on top)."""

    def __init__(self, is_min=True):
        self.heap = []
        self.is_min = is_min

    def _better(self, a, b):
        """True if `a` should sit above `b` in this heap."""
        return a < b if self.is_min else a > b

    def _parent(self, i):
        return (i - 1) // 2

    def _left(self, i):
        return 2 * i + 1

    def _right(self, i):
        return 2 * i + 2

    def insert(self, value):
        """Add a value: put it at the end, then bubble it up."""
        self.heap.append(value)
        i = len(self.heap) - 1
        # While the new value belongs above its parent, swap them.
        while i > 0 and self._better(self.heap[i], self.heap[self._parent(i)]):
            parent = self._parent(i)
            self.heap[i], self.heap[parent] = self.heap[parent], self.heap[i]
            i = parent

    def peek(self):
        """Look at the top element (smallest or biggest) without removing it."""
        return self.heap[0] if self.heap else None

    def extract_top(self):
        """Remove and return the top element (min or max)."""
        if not self.heap:
            return None
        top = self.heap[0]
        last = self.heap.pop()  # take the last element...
        if self.heap:
            self.heap[0] = last  # ...move it to the top...
            self._bubble_down(0)  # ...and push it down to its right place.
        return top

    def _bubble_down(self, i):
        """Push the element at index i down until the heap rule holds."""
        n = len(self.heap)
        while True:
            best = i
            left, right = self._left(i), self._right(i)
            if left < n and self._better(self.heap[left], self.heap[best]):
                best = left
            if right < n and self._better(self.heap[right], self.heap[best]):
                best = right
            if best == i:
                break  # already in the right place
            self.heap[i], self.heap[best] = self.heap[best], self.heap[i]
            i = best

    def heapify(self, values):
        """Turn a plain list into a heap in O(n).

        We start from the last parent and bubble each node down; the
        leaves below are already valid heaps of one element.
        """
        self.heap = list(values)
        for i in range(len(self.heap) // 2 - 1, -1, -1):
            self._bubble_down(i)

    def __len__(self):
        return len(self.heap)


if __name__ == "__main__":
    values = [64, 34, 25, 12, 22, 11, 90]

    # --- Min-heap: smallest element always on top ---
    min_heap = BinaryHeap(is_min=True)
    for value in values:
        min_heap.insert(value)
    print("Min-heap list:", min_heap.heap)
    print("Smallest (top):", min_heap.peek())
    print("Extracting in order:",
          [min_heap.extract_top() for _ in range(len(min_heap))])

    print()
    # --- Max-heap: biggest element always on top ---
    max_heap = BinaryHeap(is_min=False)
    for value in values:
        max_heap.insert(value)
    print("Max-heap list:", max_heap.heap)
    print("Biggest (top):", max_heap.peek())
    print("Extracting in order:",
          [max_heap.extract_top() for _ in range(len(max_heap))])

    print()
    # --- Heapify + heap sort demo ---
    heap = BinaryHeap(is_min=True)
    heap.heapify(values)
    print("Heapify of", values, "->", heap.heap)
    sorted_values = [heap.extract_top() for _ in range(len(heap))]
    print("Heap sort result (extract smallest repeatedly):", sorted_values)
