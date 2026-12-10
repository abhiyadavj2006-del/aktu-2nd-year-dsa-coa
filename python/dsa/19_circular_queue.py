"""
19 - Circular Queue (AKTU KCS-301 / BCS-301, Unit 2: Queues)
------------------------------------------------------------------------------
WHAT:  A queue built on a fixed-size array that REUSES empty space at
       the front by wrapping around to the start - a circle, not a line.
WHY IT MATTERS: A plain array queue (file 17) wastes space: after
       dequeues, the front slots sit empty but can never be used again.
       The circular queue fixes that, and it is a standard exam topic.
HOW IT WORKS: Keep 'front' and 'rear' as INDEXES into the array. After
       using the last slot, the next index wraps to 0 using modulo:
       rear = (rear + 1) % capacity. 'size' tracks how many items are
       stored, so we can tell full from empty (both would otherwise
       look the same).
"""

# The key formula: next index = (current index + 1) % capacity.
# Modulo (%) makes the index wrap around: 3 -> 0 when capacity is 4.


class CircularQueue:
    """A fixed-size queue on an array, with wrap-around. FIFO."""

    def __init__(self, capacity):
        self.capacity = capacity
        self.items = [None] * capacity  # the storage, all slots empty
        self.front = 0                  # index of the front item
        self.rear = -1                  # index of the last item added
        self.size = 0                   # how many items are stored now

    def is_empty(self):
        """True when nothing is stored. O(1)."""
        return self.size == 0

    def is_full(self):
        """True when every slot is used. O(1)."""
        return self.size == self.capacity

    def enqueue(self, value):
        """Add 'value' at the rear, wrapping to slot 0 if needed. O(1)."""
        if self.is_full():
            print(f"Queue OVERFLOW: cannot enqueue {value}, queue is full.")
            return
        self.rear = (self.rear + 1) % self.capacity   # wrap-around step
        self.items[self.rear] = value
        self.size += 1
        print(f"Enqueued {value}.")

    def dequeue(self):
        """Remove and return the front item, wrapping if needed. O(1)."""
        if self.is_empty():
            print("Queue UNDERFLOW: cannot dequeue, queue is empty.")
            return None
        value = self.items[self.front]
        self.items[self.front] = None   # clear the slot (optional, for display)
        self.front = (self.front + 1) % self.capacity  # wrap-around step
        self.size -= 1
        print(f"Dequeued {value}.")
        return value

    def front_value(self):
        """Return the front item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Queue is empty, no front element.")
            return None
        return self.items[self.front]

    def display(self):
        """Print the queue from front to rear, following the wrap-around."""
        if self.is_empty():
            print("Queue is empty.")
            return
        print("Queue (front -> rear):", end=" ")
        index = self.front
        for _ in range(self.size):
            print(self.items[index], end=" -> ")
            index = (index + 1) % self.capacity
        print("None")
        print(f"  (array slots: {self.items}, front={self.front}, rear={self.rear})")


if __name__ == "__main__":
    print("=== Circular Queue (wrap-around) ===")
    queue = CircularQueue(capacity=4)
    queue.enqueue(10)
    queue.enqueue(20)
    queue.enqueue(30)
    queue.enqueue(40)
    queue.display()
    queue.enqueue(50)                  # overflow: all 4 slots full

    queue.dequeue()                    # frees slot 0
    queue.dequeue()                    # frees slot 1
    queue.display()

    print("Now the freed slots at the front are reused (wrap-around):")
    queue.enqueue(50)                  # goes into slot 0
    queue.enqueue(60)                  # goes into slot 1
    queue.display()
    print("Front:", queue.front_value())

    print("Emptying the queue:")
    while not queue.is_empty():
        queue.dequeue()
    queue.dequeue()                    # underflow: already empty
