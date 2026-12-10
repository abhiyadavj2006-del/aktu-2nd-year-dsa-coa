"""
36. Binary Search Tree (BST)
============================
What it is : A binary tree with one rule: every value in the left subtree
    is smaller than the node, and every value in the right subtree is
    bigger. That rule makes searching fast and makes inorder traversal
    print the values in sorted order.
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). The BST is the most
    asked tree in exams -- insert, delete and search are all standard
    questions, and delete (with its three cases) is a classic.
How it works: Insert/search walk down the tree comparing values and going
    left or right, like a guessing game. Delete has three cases: a leaf is
    simply removed; a node with one child is replaced by that child; a node
    with two children is replaced by its inorder successor (the smallest
    value in its right subtree), which is then deleted from below.
Time complexity: Average O(log n) for insert/search/delete (balanced tree);
    Worst O(n) if values arrive already sorted (the tree becomes a line).
    Space: O(h) recursion stack.
"""


class Node:
    """One BST node: a value plus links to smaller (left) / bigger (right)."""

    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None


class BST:
    """Binary Search Tree with insert, search, delete and traversals."""

    def insert(self, root, value):
        """Insert `value` and return the (possibly new) root of the subtree."""
        if root is None:
            return Node(value)  # empty spot found -- plant the new node here
        if value < root.value:
            root.left = self.insert(root.left, value)   # go left: smaller
        elif value > root.value:
            root.right = self.insert(root.right, value)  # go right: bigger
        # Equal values are ignored (no duplicates in this simple BST).
        return root

    def search(self, root, value):
        """Return True if `value` is in the tree, else False."""
        if root is None:
            return False
        if value == root.value:
            return True
        if value < root.value:
            return self.search(root.left, value)
        return self.search(root.right, value)

    def _min_value_node(self, node):
        """Smallest value in a subtree = keep going left until you can't."""
        current = node
        while current.left is not None:
            current = current.left
        return current

    def delete(self, root, value):
        """Delete `value` and return the (possibly new) root of the subtree."""
        if root is None:
            return None  # value not found
        if value < root.value:
            root.left = self.delete(root.left, value)
        elif value > root.value:
            root.right = self.delete(root.right, value)
        else:
            # Found the node to delete -- three cases:
            if root.left is None:
                return root.right   # case 1/2: leaf or only right child
            if root.right is None:
                return root.left    # case 2: only left child
            # Case 3: two children. Replace with the inorder successor
            # (smallest value in the right subtree), then delete that
            # successor from the right subtree.
            successor = self._min_value_node(root.right)
            root.value = successor.value
            root.right = self.delete(root.right, successor.value)
        return root

    def modify(self, root, old_value, new_value):
        """Change `old_value` to `new_value`: delete, then insert again.

        (A BST cannot just overwrite a value, because the new value might
        belong somewhere else in the tree.)
        """
        if not self.search(root, old_value):
            print(f"  {old_value} not found, cannot modify.")
            return root
        root = self.delete(root, old_value)
        return self.insert(root, new_value)

    def inorder(self, root, result=None):
        """Left, node, right -- prints BST values in sorted order."""
        if result is None:
            result = []
        if root is not None:
            self.inorder(root.left, result)
            result.append(root.value)
            self.inorder(root.right, result)
        return result

    def preorder(self, root, result=None):
        """Node, left, right."""
        if result is None:
            result = []
        if root is not None:
            result.append(root.value)
            self.preorder(root.left, result)
            self.preorder(root.right, result)
        return result


if __name__ == "__main__":
    bst = BST()
    root = None
    for value in [50, 30, 70, 20, 40, 60, 80]:
        root = bst.insert(root, value)
    print("Inorder (sorted):", bst.inorder(root))
    print("Preorder:        ", bst.preorder(root))

    print("Search 40:", bst.search(root, 40))
    print("Search 99:", bst.search(root, 99))

    root = bst.delete(root, 20)   # leaf node
    print("After deleting leaf 20:      ", bst.inorder(root))
    root = bst.delete(root, 30)   # node with one child (40)
    print("After deleting 30 (1 child): ", bst.inorder(root))
    root = bst.delete(root, 50)   # node with two children (the root)
    print("After deleting 50 (2 children):", bst.inorder(root))

    root = bst.modify(root, 60, 55)
    print("After modifying 60 -> 55:    ", bst.inorder(root))
