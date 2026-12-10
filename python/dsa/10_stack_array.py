"""
10 - Stack Using an Array (AKTU KCS-301 / BCS-301, Unit 2: Stacks)
------------------------------------------------------------------------------
WHAT:  A stack (Last In, First Out - LIFO) built on a Python list, with
       push, pop, peek, isEmpty and isFull.
WHY IT MATTERS: Stacks are the heart of Unit 2 - function calls, undo,
       expression conversion and evaluation all use them. This is the
       simplest possible stack, so learn it first.
HOW IT WORKS: Think of a pile of plates: you add (push) on top and take
       (pop) from the top. The 'top' is the end of the list. Pushing onto
       a full stack is "overflow"; popping an empty stack is "underflow".
"""

# A stack = a list where we only ever touch the END (the "top").


class Stack:
    """A fixed-size stack built on a list. LIFO: last in, first out."""

    def __init__(self, capacity):
        self.capacity = capacity   # maximum number of items
        self.items = []            # the list itself; end = top of stack

    def is_empty(self):
        """True when there is nothing to pop. O(1)."""
        return len(self.items) == 0

    def is_full(self):
        """True when no more items fit. O(1)."""
        return len(self.items) == self.capacity

    def push(self, value):
        """Put 'value' on top of the stack. O(1)."""
        if self.is_full():
            print(f"Stack OVERFLOW: cannot push {value}, stack is full.")
            return
        self.items.append(value)
        print(f"Pushed {value}.")

    def pop(self):
        """Remove and return the top item. O(1)."""
        if self.is_empty():
            print("Stack UNDERFLOW: cannot pop, stack is empty.")
            return None
        value = self.items.pop()   # list.pop() removes the last item
        print(f"Popped {value}.")
        return value

    def peek(self):
        """Return the top item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Stack is empty, nothing to peek.")
            return None
        return self.items[-1]

    def display(self):
        """Print the stack from bottom to top."""
        print("Stack (bottom -> top):", self.items)


if __name__ == "__main__":
    print("=== Stack Using an Array (LIFO) ===")
    stack = Stack(capacity=4)
    stack.push(10)
    stack.push(20)
    stack.push(30)
    stack.display()
    print("Top element (peek):", stack.peek())

    stack.pop()                    # 30 comes out first - last in, first out
    stack.display()

    stack.push(40)
    stack.push(50)
    stack.push(60)                 # overflow: capacity is 4
    stack.display()

    print("Emptying the stack:")
    while not stack.is_empty():
        stack.pop()
    stack.pop()                    # underflow: already empty
