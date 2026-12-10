"""
21 - Priority Queue (AKTU KCS-301 / BCS-301, Unit 2: Queues)
------------------------------------------------------------------------------
WHAT:  A queue where every item carries a PRIORITY, and the item with
       the HIGHEST priority leaves first - no matter when it arrived.
WHY IT MATTERS: Real systems are full of priorities: hospital
       emergency rooms (critical patients first), CPU scheduling
       (urgent jobs first), printer queues. A standard exam topic.
HOW IT WORKS: Items are stored as (priority, value) pairs, kept sorted
       by priority. Insert puts the new item in its sorted place;
       delete removes the highest-priority item (the front). Here a
       bigger number means a higher priority.
"""

# Each item is a pair: (priority, value). The list stays sorted so that
# the highest priority is always at index 0 (the front).


class PriorityQueue:
    """A priority queue: highest priority is served first."""

    def __init__(self):
        self.items = []                # list of (priority, value), sorted

    def is_empty(self):
        return len(self.items) == 0

    def insert(self, value, priority):
        """Insert 'value' with its 'priority', keeping the list sorted
        from highest priority to lowest. Time: O(n)."""
        new_item = (priority, value)
        index = 0
        # Walk past every item with a HIGHER priority - the new item
        # goes after them. (Equal priority: newcomer goes after the
        # ones already waiting, so same-priority items stay in order.)
        while index < len(self.items) and self.items[index][0] >= priority:
            index += 1
        self.items.insert(index, new_item)
        print(f"Inserted '{value}' with priority {priority}.")

    def delete(self):
        """Remove and return the highest-priority item. Time: O(n)."""
        if self.is_empty():
            print("Priority queue UNDERFLOW: nothing to delete.")
            return None
        priority, value = self.items.pop(0)
        print(f"Deleted '{value}' (priority {priority}).")
        return value

    def peek(self):
        """Return the highest-priority item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Priority queue is empty.")
            return None
        return self.items[0][1]

    def display(self):
        """Print items from highest priority to lowest."""
        if self.is_empty():
            print("Priority queue is empty.")
            return
        print("Priority queue (highest -> lowest):", end=" ")
        for priority, value in self.items:
            print(f"{value}(p{priority})", end=" -> ")
        print("None")


if __name__ == "__main__":
    print("=== Priority Queue (highest priority first) ===")
    pq = PriorityQueue()
    pq.insert("Print report", 1)       # low priority
    pq.insert("System crash alert", 5) # highest priority
    pq.insert("Email backup", 2)
    pq.insert("Security patch", 4)
    pq.display()

    print("\nServing items - the crash alert goes first, not the report:")
    while not pq.is_empty():
        pq.delete()
    pq.delete()                        # underflow: already empty

    print("\nSame priority keeps arrival order (FIFO among equals):")
    pq.insert("Task A", 3)
    pq.insert("Task B", 3)
    pq.insert("Task C", 3)
    pq.display()
    pq.delete()                        # Task A first - it arrived first
