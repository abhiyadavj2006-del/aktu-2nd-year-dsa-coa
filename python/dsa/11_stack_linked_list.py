"""
11 - Stack Using a Linked List (AKTU KCS-301 / BCS-301, Unit 2: Stacks)
------------------------------------------------------------------------------
WHAT:  The same stack operations as file 10 (push, pop, peek, isEmpty),
       but built on a linked list instead of an array.
WHY IT MATTERS: Shows that a stack is an IDEA (LIFO), not one fixed
       implementation. The linked version has no fixed size, so it can
       never overflow - a common exam comparison question.
HOW IT WORKS: The top of the stack is the HEAD of the list. Pushing
       inserts a node at the head; popping removes the head node. Both
       are O(1) because the head is always right there - no walking.
"""

# This file builds on file 04 (singly linked list). If the Node idea is
# new, read 04 first - here we only ever insert/delete at the head.


class Node:
    """One stack element: data + link to the node below it."""

    def __init__(self, data):
        self.data = data
        self.next = None


class Stack:
    """A stack built on a linked list. No fixed size, so no overflow."""

    def __init__(self):
        self.top = None            # head of the list = top of the stack

    def is_empty(self):
        """True when there is nothing to pop. O(1)."""
        return self.top is None

    def push(self, value):
        """Put 'value' on top: insert a node at the head. O(1)."""
        new_node = Node(value)
        new_node.next = self.top   # new node points at the old top
        self.top = new_node        # top now points at the new node
        print(f"Pushed {value}.")

    def pop(self):
        """Remove and return the top item. O(1)."""
        if self.is_empty():
            print("Stack UNDERFLOW: cannot pop, stack is empty.")
            return None
        value = self.top.data
        self.top = self.top.next   # move top down to the next node
        print(f"Popped {value}.")
        return value

    def peek(self):
        """Return the top item WITHOUT removing it. O(1)."""
        if self.is_empty():
            print("Stack is empty, nothing to peek.")
            return None
        return self.top.data

    def display(self):
        """Print the stack from top to bottom."""
        if self.is_empty():
            print("Stack is empty.")
            return
        current = self.top
        print("Stack (top -> bottom):", end=" ")
        while current is not None:
            print(current.data, end=" -> ")
            current = current.next
        print("None")


if __name__ == "__main__":
    print("=== Stack Using a Linked List (LIFO) ===")
    stack = Stack()
    stack.push(10)
    stack.push(20)
    stack.push(30)
    stack.display()
    print("Top element (peek):", stack.peek())

    stack.pop()
    stack.display()

    print("Pushing many items - no overflow, the list just grows:")
    for value in [40, 50, 60, 70, 80]:
        stack.push(value)
    stack.display()

    print("Emptying the stack:")
    while not stack.is_empty():
        stack.pop()
    stack.pop()                    # underflow: already empty
