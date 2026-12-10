"""
20 - Double-Ended Queue / Deque (AKTU KCS-301 / BCS-301, Unit 2: Queues)
------------------------------------------------------------------------------
WHAT:  A queue where items can be added AND removed from BOTH ends:
       insert/delete at front, insert/delete at rear.
WHY IT MATTERS: The most flexible queue - it can act as a stack (use
       one end only) or as a normal queue. Used in scheduling and in
       algorithms like sliding-window problems. A common exam question.
HOW IT WORKS: A Python list already supports both ends: append/pop()
       at the rear, insert(0, ...)/pop(0) at the front. (In real code a
       collections.deque is faster at the front, but this plain-list
       version shows the logic most clearly for a first-time learner.)
"""

# A deque = a list where BOTH ends are open. Front = index 0, rear = end.


class Deque:
    """A double-ended queue built on a list."""

    def __init__(self, capacity):
        self.capacity = capacity
        self.items = []

    def is_empty(self):
        return len(self.items) == 0

    def is_full(self):
        return len(self.items) == self.capacity

    def insert_front(self, value):
        """Add 'value' at the front end. O(n) for a plain list."""
        if self.is_full():
            print(f"Deque OVERFLOW: cannot insert {value} at front.")
            return
        self.items.insert(0, value)
        print(f"Inserted {value} at front.")

    def insert_rear(self, value):
        """Add 'value' at the rear end. O(1)."""
        if self.is_full():
            print(f"Deque OVERFLOW: cannot insert {value} at rear.")
            return
        self.items.append(value)
        print(f"Inserted {value} at rear.")

    def delete_front(self):
        """Remove and return the front item. O(n) for a plain list."""
        if self.is_empty():
            print("Deque UNDERFLOW: cannot delete from front.")
            return None
        value = self.items.pop(0)
        print(f"Deleted {value} from front.")
        return value

    def delete_rear(self):
        """Remove and return the rear item. O(1)."""
        if self.is_empty():
            print("Deque UNDERFLOW: cannot delete from rear.")
            return None
        value = self.items.pop()
        print(f"Deleted {value} from rear.")
        return value

    def get_front(self):
        """Peek at the front item without removing it. O(1)."""
        return self.items[0] if not self.is_empty() else None

    def get_rear(self):
        """Peek at the rear item without removing it. O(1)."""
        return self.items[-1] if not self.is_empty() else None

    def display(self):
        """Print the deque from front to rear."""
        print("Deque (front -> rear):", self.items)


if __name__ == "__main__":
    print("=== Double-Ended Queue (Deque) ===")
    dq = Deque(capacity=5)
    dq.insert_rear(10)
    dq.insert_rear(20)
    dq.insert_front(5)
    dq.insert_front(1)
    dq.display()
    print("Front:", dq.get_front(), " Rear:", dq.get_rear())

    dq.delete_front()                  # removes 1
    dq.delete_rear()                   # removes 20
    dq.display()

    print("A deque can behave like a stack (rear only):")
    dq.insert_rear(30)
    dq.delete_rear()                   # last in, first out
    dq.display()

    print("A deque can behave like a queue (rear in, front out):")
    dq.insert_rear(40)
    dq.delete_front()                  # first in, first out
    dq.display()
