"""
04 - Singly Linked List (AKTU KCS-301 / BCS-301, Unit 1: Linked Lists)
------------------------------------------------------------------------------
WHAT:  A list where each element (node) holds data plus a link to the
       NEXT node. Insert at beginning/end/position, delete, search,
       traverse and reverse it.
WHY IT MATTERS: The most important data structure in Unit 1. Exams ask
       for insertion/deletion algorithms, and stacks/queues are often
       built on linked lists later. Unlike arrays, a linked list grows
       without shifting elements.
HOW IT WORKS: A Node has two parts: 'data' and 'next' (the address of
       the next node, or None at the end). We keep a 'head' pointer to
       the first node. To insert, we re-point a few 'next' links; to
       delete, we skip over the unwanted node.
"""

# A node = one box holding data + a link (next) to the following box.


class Node:
    """One element of the list."""

    def __init__(self, data):
        self.data = data
        self.next = None          # None means "no next node" (end of list)


class SinglyLinkedList:
    """A singly linked list, tracked by its head (first node)."""

    def __init__(self):
        self.head = None

    def is_empty(self):
        """True when the list has no nodes."""
        return self.head is None

    def insert_begin(self, data):
        """Insert at the start. Time: O(1) - no shifting needed."""
        new_node = Node(data)
        new_node.next = self.head   # new node points at the old first node
        self.head = new_node        # head now points at the new node

    def insert_end(self, data):
        """Insert at the end. Time: O(n) - we must walk to the last node."""
        new_node = Node(data)
        if self.is_empty():
            self.head = new_node
            return
        current = self.head
        while current.next is not None:   # walk until the last node
            current = current.next
        current.next = new_node

    def insert_at(self, position, data):
        """Insert at a given position (0 = first). Time: O(n)."""
        if position == 0:
            self.insert_begin(data)
            return
        new_node = Node(data)
        current = self.head
        index = 0
        # Stop at the node just BEFORE the target position.
        while current is not None and index < position - 1:
            current = current.next
            index += 1
        if current is None:
            print(f"Position {position} is beyond the list.")
            return
        new_node.next = current.next
        current.next = new_node

    def delete(self, value):
        """Delete the first node holding 'value'. Time: O(n)."""
        if self.is_empty():
            print("List is empty, nothing to delete.")
            return
        if self.head.data == value:       # the value is in the first node
            self.head = self.head.next
            print(f"Deleted {value}.")
            return
        current = self.head
        # Walk until the node AFTER current holds the value.
        while current.next is not None and current.next.data != value:
            current = current.next
        if current.next is None:
            print(f"{value} not found.")
        else:
            current.next = current.next.next   # skip over the unwanted node
            print(f"Deleted {value}.")

    def search(self, value):
        """Return the position of 'value', or -1 if absent. Time: O(n)."""
        current = self.head
        position = 0
        while current is not None:
            if current.data == value:
                return position
            current = current.next
            position += 1
        return -1

    def reverse(self):
        """Reverse the list in place, by flipping every 'next' link. O(n)."""
        previous = None
        current = self.head
        while current is not None:
            next_node = current.next   # remember the next node first
            current.next = previous    # flip the link backwards
            previous = current
            current = next_node
        self.head = previous

    def traverse(self):
        """Walk the list and print every value. Time: O(n)."""
        if self.is_empty():
            print("List is empty.")
            return
        current = self.head
        print("List:", end=" ")
        while current is not None:
            print(current.data, end=" -> ")
            current = current.next
        print("None")


if __name__ == "__main__":
    print("=== Singly Linked List ===")
    sll = SinglyLinkedList()
    sll.insert_end(10)
    sll.insert_end(20)
    sll.insert_end(30)
    sll.traverse()

    sll.insert_begin(5)
    print("After inserting 5 at the beginning:")
    sll.traverse()

    sll.insert_at(2, 15)
    print("After inserting 15 at position 2:")
    sll.traverse()

    print("Position of 20:", sll.search(20))
    print("Position of 99:", sll.search(99))

    sll.delete(15)
    sll.traverse()
    sll.delete(99)

    sll.reverse()
    print("After reversing:")
    sll.traverse()
