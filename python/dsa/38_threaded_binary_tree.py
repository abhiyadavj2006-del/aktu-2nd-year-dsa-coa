"""
38. Threaded Binary Tree (Inorder-Threaded)
=============================================
What it is : A binary tree where empty (None) child pointers are reused as
    "threads" -- shortcuts pointing to the node's inorder predecessor
    (left thread) or inorder successor (right thread).
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). Threads let us walk
    the tree in inorder WITHOUT recursion and WITHOUT a stack -- a classic
    exam topic on "space-efficient traversal".
How it works: We build a normal BST, then do one inorder pass and link
    every empty right pointer to the next node in inorder, and every empty
    left pointer to the previous node. To traverse: start at the leftmost
    node, print it, then follow its right thread (or go to the leftmost
    node of its right subtree) and repeat.
Time complexity: Building O(n); inorder traversal O(n) with no extra
    memory. Space: O(1) extra for traversal (no stack, no recursion).
"""


class Node:
    """A tree node. `left_thread`/`right_thread` tell us whether a pointer
    is a real child (False) or a shortcut thread to a neighbour (True)."""

    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None
        self.left_thread = False
        self.right_thread = False


def insert(root, value):
    """Insert into the BST the normal way (threads are added later)."""
    if root is None:
        return Node(value)
    if value < root.value:
        root.left = insert(root.left, value)
    elif value > root.value:
        root.right = insert(root.right, value)
    return root


def create_threads(root):
    """Fill in the threads with one inorder pass.

    We walk the tree in inorder, keeping the previously visited node.
    Whenever a node has no left child, its left pointer becomes a thread
    to the previous node; whenever the previous node has no right child,
    its right pointer becomes a thread to the current node.
    """
    prev = [None]  # the node visited just before the current one

    def inorder(node):
        if node is None:
            return
        inorder(node.left)
        # Left thread: if no left child, point to the inorder predecessor.
        if node.left is None:
            node.left = prev[0]
            node.left_thread = True
        # Right thread of the previous node: if it has no right child,
        # point it forward to this node (its inorder successor).
        if prev[0] is not None and prev[0].right is None:
            prev[0].right = node
            prev[0].right_thread = True
        prev[0] = node
        inorder(node.right)

    inorder(root)


def leftmost(node):
    """Go down the real left children until the leftmost node is reached."""
    while node is not None and not node.left_thread and node.left is not None:
        node = node.left
    return node


def inorder_threaded(root):
    """Inorder traversal using only threads -- no recursion, no stack.

    Start at the leftmost node. Then repeatedly: print the node, and move
    to its inorder successor -- follow the right thread if there is one,
    otherwise go to the leftmost node of the right subtree.
    """
    result = []
    current = leftmost(root)
    while current is not None:
        result.append(current.value)
        if current.right_thread:
            current = current.right  # a thread: jump straight to successor
        else:
            # a real right child: the successor is the leftmost node below it
            current = leftmost(current.right)
    return result


if __name__ == "__main__":
    root = None
    for value in [50, 30, 70, 20, 40, 60, 80]:
        root = insert(root, value)
    create_threads(root)

    print("Inorder via threads (no recursion, no stack):",
          inorder_threaded(root))
    print("Expected (sorted order):                        ",
          [20, 30, 40, 50, 60, 70, 80])
    print("Threads used: empty child pointers now point to the")
    print("inorder predecessor / successor instead of being None.")
