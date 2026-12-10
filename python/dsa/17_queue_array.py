"""
17 - Queue Using an Array (AKTU KCS-301 / BCS-301, Unit 2: Queues)
------------------------------------------------------------------------------
WHAT:  A queue (First In, First Out - FIFO) built on a Python list,
       with enqueue, dequeue, front, rear, isEmpty and isFull.
WHY IT MATTERS: Queues are the second half of Unit 2. They model any
       real waiting line - printer jobs, customer service, CPU tasks.
       The contrast with the stack (LIFO) is a favourite exam point.
HOW IT WORKS: Think of a ticket counter line: people join (enqueue) at
       the REAR and leave (dequeue) from the FRONT. The first person in
       is the first person out. Here front is index 0 and rear is the
       end of the list.
"""

# A queue = a list where we add at the END (rear) and remove from the
# FRONT (index 0). Opposite of a stack, where both ends are the same.


class Queue:
    """A fixed-size queue built on a list. FIFO: first in, first out."""

    def __init__(self, capacity):
        self.capacity = capacity
        self.items = []                # front = items[0], rear = items[-1]

    def is_empty(self):
        """True when there is nothing to dequeue. O(1)."""
        return len(self.items) == 0

    def is_full(self):
        """True when no more items fit. O(1)."""
        return len(self.items) == self.capacity

    def enqueue(self, value):
        """Add 'value' at the rear of the queue. O(1)."""
        if self.is_full():
            print(f"Queue OVERFLOW: cannot enqueue {value}, queue is full.")
            return
        self.items.append(value)
        print(f"Enqueued {value}.")

    def dequeue(self):
        """Remove and return the front item. O(n) here, because the list
        shifts left after removing index 0 (file 19 fixes this)."""
        if self.is_empty():
            print("Queue UNDERFLOW: cannot dequeue, queue is empty.")
            return None
        value = self.items.pop(0)      # remove the first element
        print(f"Dequeued {value}.")
        return value

    def front(self):
        """Return the front item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Queue is empty, no front element.")
            return None
        return self.items[0]

    def rear(self):
        """Return the rear item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Queue is empty, no rear element.")
            return None
        return self.items[-1]

    def display(self):
        """Print the queue from front to rear."""
        print("Queue (front -> rear):", self.items)


if __name__ == "__main__":
    print("=== Queue Using an Array (FIFO) ===")
    queue = Queue(capacity=4)
    queue.enqueue(10)
    queue.enqueue(20)
    queue.enqueue(30)
    queue.display()
    print("Front:", queue.front(), " Rear:", queue.rear())

    queue.dequeue()                    # 10 leaves first - first in, first out
    queue.display()

    queue.enqueue(40)
    queue.enqueue(50)
    queue.enqueue(60)                  # overflow: capacity is 4
    queue.display()

    print("Emptying the queue:")
    while not queue.is_empty():
        queue.dequeue()
    queue.dequeue()                    # underflow: already empty
