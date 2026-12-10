"""
18 - Queue Using a Linked List (AKTU KCS-301 / BCS-301, Unit 2: Queues)
------------------------------------------------------------------------------
WHAT:  The same queue operations as file 17 (enqueue, dequeue, front,
       rear, isEmpty), but built on a linked list instead of an array.
WHY IT MATTERS: The linked version fixes two problems of the array
       version: no fixed size (no overflow), and dequeue is O(1) instead
       of O(n) because nothing has to shift.
HOW IT WORKS: Keep TWO pointers: 'front' (head) and 'rear' (tail).
       Enqueue adds a node at the rear; dequeue removes the node at the
       front. Both touch only an end of the list, so both are O(1).
"""

# This file builds on file 04 (singly linked list). The only new idea is
# keeping a 'rear' pointer as well, so enqueue never has to walk the list.


class Node:
    """One queue element: data + link to the next element."""

    def __init__(self, data):
        self.data = data
        self.next = None


class Queue:
    """A queue built on a linked list. No fixed size, so no overflow."""

    def __init__(self):
        self.front = None              # head: where items leave
        self.rear = None               # tail: where items join

    def is_empty(self):
        """True when there is nothing to dequeue. O(1)."""
        return self.front is None

    def enqueue(self, value):
        """Add 'value' at the rear. O(1) - the rear pointer is right there."""
        new_node = Node(value)
        if self.is_empty():
            self.front = self.rear = new_node
        else:
            self.rear.next = new_node  # old rear points to the new node
            self.rear = new_node       # rear moves to the new node
        print(f"Enqueued {value}.")

    def dequeue(self):
        """Remove and return the front item. O(1)."""
        if self.is_empty():
            print("Queue UNDERFLOW: cannot dequeue, queue is empty.")
            return None
        value = self.front.data
        self.front = self.front.next   # front moves to the next node
        if self.front is None:
            self.rear = None           # queue became empty - rear too
        print(f"Dequeued {value}.")
        return value

    def front_value(self):
        """Return the front item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Queue is empty, no front element.")
            return None
        return self.front.data

    def rear_value(self):
        """Return the rear item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Queue is empty, no rear element.")
            return None
        return self.rear.data

    def display(self):
        """Print the queue from front to rear."""
        if self.is_empty():
            print("Queue is empty.")
            return
        current = self.front
        print("Queue (front -> rear):", end=" ")
        while current is not None:
            print(current.data, end=" -> ")
            current = current.next
        print("None")


if __name__ == "__main__":
    print("=== Queue Using a Linked List (FIFO) ===")
    queue = Queue()
    queue.enqueue(10)
    queue.enqueue(20)
    queue.enqueue(30)
    queue.display()
    print("Front:", queue.front_value(), " Rear:", queue.rear_value())

    queue.dequeue()
    queue.display()

    print("Enqueueing many items - no overflow, the list just grows:")
    for value in [40, 50, 60, 70]:
        queue.enqueue(value)
    queue.display()

    print("Emptying the queue:")
    while not queue.is_empty():
        queue.dequeue()
    queue.dequeue()                    # underflow: already empty
