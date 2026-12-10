"""
06 - Circular Linked List (AKTU KCS-301 / BCS-301, Unit 1: Linked Lists)
------------------------------------------------------------------------------
WHAT:  A singly linked list whose LAST node points back to the FIRST node,
       forming a circle. Insert/delete/traverse.
WHY IT MATTERS: Used wherever things repeat in a loop - round-robin
       scheduling, a playlist on repeat, or a game where players take
       turns. A common exam question is how it differs from a singly
       linked list.
HOW IT WORKS: Exactly like a singly linked list, except the tail's
       'next' points to the head instead of None. So traversal must stop
       when we come back to the head, or it would loop forever!
"""

# Same Node as the singly linked list: data + next link.


class Node:
    """One element of the circular list."""

    def __init__(self, data):
        self.data = data
        self.next = None


class CircularLinkedList:
    """A circular list, tracked by its head (first node)."""

    def __init__(self):
        self.head = None

    def is_empty(self):
        return self.head is None

    def insert_begin(self, data):
        """Insert at the start. Time: O(n) - we must find the last node
        (the tail) to re-point its 'next' to the new head."""
        new_node = Node(data)
        if self.is_empty():
            # Only one node: it points to itself, making a circle of one.
            new_node.next = new_node
            self.head = new_node
            return
        tail = self.head
        while tail.next != self.head:   # walk until we are back at the head
            tail = tail.next
        new_node.next = self.head
        tail.next = new_node
        self.head = new_node

    def insert_end(self, data):
        """Insert at the end. Time: O(n)."""
        new_node = Node(data)
        if self.is_empty():
            new_node.next = new_node
            self.head = new_node
            return
        tail = self.head
        while tail.next != self.head:
            tail = tail.next
        tail.next = new_node
        new_node.next = self.head      # new tail points back to the head

    def delete(self, value):
        """Delete the first node holding 'value'. Time: O(n)."""
        if self.is_empty():
            print("List is empty, nothing to delete.")
            return
        current = self.head
        previous = None
        while True:
            if current.data == value:
                break
            previous = current
            current = current.next
            if current == self.head:   # came full circle - not found
                print(f"{value} not found.")
                return
        if current == self.head and current.next == self.head:
            self.head = None           # it was the only node
        elif current == self.head:
            # Deleting the head: find the tail and point it at the new head.
            tail = self.head
            while tail.next != self.head:
                tail = tail.next
            self.head = current.next
            tail.next = self.head
        else:
            previous.next = current.next   # skip over the deleted node
        print(f"Deleted {value}.")

    def traverse(self):
        """Walk once around the circle and print every value. O(n).
        NOTE: the loop stops when we return to the head - never use
        'while current is not None' here, or it would never stop!"""
        if self.is_empty():
            print("List is empty.")
            return
        current = self.head
        print("List:", end=" ")
        while True:
            print(current.data, end=" -> ")
            current = current.next
            if current == self.head:   # one full round done
                break
        print("(back to head)")


if __name__ == "__main__":
    print("=== Circular Linked List ===")
    cll = CircularLinkedList()
    cll.insert_end(10)
    cll.insert_end(20)
    cll.insert_end(30)
    cll.traverse()

    cll.insert_begin(5)
    print("After inserting 5 at the beginning:")
    cll.traverse()

    cll.delete(20)
    print("After deleting 20:")
    cll.traverse()

    cll.delete(5)
    print("After deleting the head (5):")
    cll.traverse()

    cll.delete(99)
    print("Traversing again shows the circle is still intact:")
    cll.traverse()
