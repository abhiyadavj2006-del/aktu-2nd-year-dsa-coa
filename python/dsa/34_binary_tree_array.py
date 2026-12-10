"""
34. Binary Tree -- Array Representation
========================================
What it is : A binary tree stored in a plain list instead of linked nodes:
    the root is at index 0, and for any node at index i, its left child is
    at 2*i+1 and its right child is at 2*i+2.
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). This layout is how
    heaps are stored, and it is the simplest way to build a tree from a
    level-order list -- a common exam question.
How it works: We build the list level by level (like reading the tree row
    by row). Traversals use the index formulas: inorder = left, root,
    right; preorder = root, left, right; postorder = left, right, root.
Time complexity: Building O(n); each traversal O(n); finding a node O(n)
    in the worst case. Space: O(n) for the list (+ O(h) recursion stack).
"""


class ArrayBinaryTree:
    """A binary tree stored in a list, built level by level."""

    def __init__(self, values):
        # `values` is the level-order list; None means "no node here".
        self.tree = list(values)

    def _left(self, i):
        return 2 * i + 1

    def _right(self, i):
        return 2 * i + 2

    def _valid(self, i):
        """True if index i holds a real node (inside the list, not None)."""
        return 0 <= i < len(self.tree) and self.tree[i] is not None

    def inorder(self, i=0, result=None):
        """Left subtree, then node, then right subtree."""
        if result is None:
            result = []
        if self._valid(i):
            self.inorder(self._left(i), result)
            result.append(self.tree[i])
            self.inorder(self._right(i), result)
        return result

    def preorder(self, i=0, result=None):
        """Node first, then left subtree, then right subtree."""
        if result is None:
            result = []
        if self._valid(i):
            result.append(self.tree[i])
            self.preorder(self._left(i), result)
            self.preorder(self._right(i), result)
        return result

    def postorder(self, i=0, result=None):
        """Left subtree, then right subtree, then the node."""
        if result is None:
            result = []
        if self._valid(i):
            self.postorder(self._left(i), result)
            self.postorder(self._right(i), result)
            result.append(self.tree[i])
        return result

    def display(self):
        """Print the list with each node's children, so the shape is visible."""
        print("Array:", self.tree)
        for i, value in enumerate(self.tree):
            if value is None:
                continue
            left = self.tree[self._left(i)] if self._valid(self._left(i)) else None
            right = self.tree[self._right(i)] if self._valid(self._right(i)) else None
            print(f"  Node {value} (index {i}): left = {left}, right = {right}")


if __name__ == "__main__":
    # Level-order list for this tree:
    #         1
    #       /   \
    #      2     3
    #     / \   /
    #    4   5 6
    tree = ArrayBinaryTree([1, 2, 3, 4, 5, 6])
    tree.display()
    print()
    print("Inorder   (left, root, right):", tree.inorder())
    print("Preorder  (root, left, right):", tree.preorder())
    print("Postorder (left, right, root):", tree.postorder())
