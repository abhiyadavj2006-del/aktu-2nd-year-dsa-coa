"""
05 - Doubly Linked List (AKTU KCS-301 / BCS-301, Unit 1: Linked Lists)
------------------------------------------------------------------------------
WHAT:  A list where each node has TWO links: 'prev' (previous node) and
       'next' (next node). Insert/delete, and traverse forwards AND
       backwards.
WHY IT MATTERS: The natural next step after the singly linked list.
       Two-way links make deletion and backward walking easy - a common
       exam question is "how is a doubly linked list better than singly?".
HOW IT WORKS: Same idea as the singly linked list, but every insertion
       or deletion must fix TWO links (the neighbours' prev and next).
       The extra link costs a little memory but saves walking from the
       start when we need to go backwards.
"""

# A node here has THREE parts: data, prev link, next link.


class Node:
    """One element of the doubly linked list."""

    def __init__(self, data):
        self.data = data
        self.prev = None          # link to the previous node
        self.next = None          # link to the next node


class DoublyLinkedList:
    """A doubly linked list, tracked by its head (first node)."""

    def __init__(self):
        self.head = None

    def is_empty(self):
        return self.head is None

    def insert_begin(self, data):
        """Insert at the start. Time: O(1)."""
        new_node = Node(data)
        new_node.next = self.head
        if self.head is not None:
            self.head.prev = new_node   # old first node now points back
        self.head = new_node

    def insert_end(self, data):
        """Insert at the end. Time: O(n)."""
        new_node = Node(data)
        if self.is_empty():
            self.head = new_node
            return
        current = self.head
        while current.next is not None:
            current = current.next
        current.next = new_node
        new_node.prev = current         # new node points back to old last

    def insert_at(self, position, data):
        """Insert at a given position (0 = first). Time: O(n)."""
        if position == 0:
            self.insert_begin(data)
            return
        new_node = Node(data)
        current = self.head
        index = 0
        while current is not None and index < position - 1:
            current = current.next
            index += 1
        if current is None:
            print(f"Position {position} is beyond the list.")
            return
        new_node.next = current.next
        new_node.prev = current
        if current.next is not None:
            current.next.prev = new_node
        current.next = new_node

    def delete(self, value):
        """Delete the first node holding 'value'. Time: O(n)."""
        if self.is_empty():
            print("List is empty, nothing to delete.")
            return
        current = self.head
        while current is not None and current.data != value:
            current = current.next
        if current is None:
            print(f"{value} not found.")
            return
        # Fix the neighbours so they link to each other, skipping 'current'.
        if current.prev is not None:
            current.prev.next = current.next
        else:
            self.head = current.next    # deleted node was the first one
        if current.next is not None:
            current.next.prev = current.prev
        print(f"Deleted {value}.")

    def traverse_forward(self):
        """Walk from head to tail using 'next' links. Time: O(n)."""
        if self.is_empty():
            print("List is empty.")
            return
        current = self.head
        print("Forward :", end=" ")
        while current is not None:
            print(current.data, end=" <-> ")
            current = current.next
        print("None")

    def traverse_backward(self):
        """Walk from tail to head using 'prev' links. Time: O(n)."""
        if self.is_empty():
            print("List is empty.")
            return
        current = self.head
        while current.next is not None:  # first reach the last node
            current = current.next
        print("Backward:", end=" ")
        while current is not None:
            print(current.data, end=" <-> ")
            current = current.prev
        print("None")


if __name__ == "__main__":
    print("=== Doubly Linked List ===")
    dll = DoublyLinkedList()
    dll.insert_end(10)
    dll.insert_end(20)
    dll.insert_end(30)
    dll.traverse_forward()
    dll.traverse_backward()

    dll.insert_begin(5)
    print("After inserting 5 at the beginning:")
    dll.traverse_forward()
    dll.traverse_backward()

    dll.insert_at(2, 15)
    print("After inserting 15 at position 2:")
    dll.traverse_forward()

    dll.delete(20)
    print("After deleting 20:")
    dll.traverse_forward()
    dll.traverse_backward()

    dll.delete(99)
