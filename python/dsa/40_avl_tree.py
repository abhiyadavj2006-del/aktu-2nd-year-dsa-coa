"""
40. AVL Tree (Self-Balancing BST)
==================================
What it is : A binary search tree that keeps itself balanced after every
    insert: the heights of any node's left and right subtrees never differ
    by more than 1. "AVL" is named after its inventors Adelson-Velsky
    and Landis.
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). A plain BST can
    degrade into a slow line (O(n)); the AVL tree guarantees O(log n)
    search/insert/delete, and its four rotations are a classic exam topic.
How it works: Each node stores its height. After an insert we check the
    "balance factor" (left height - right height) on the way back up. If a
    node is unbalanced we fix it with a rotation: LL = single right
    rotation, RR = single left rotation, LR = left then right rotation,
    RL = right then left rotation.
Time complexity: O(log n) for insert/search/delete (tree stays balanced).
    Space: O(log n) recursion stack.
"""


class Node:
    """An AVL node: value, left/right children, and its own height."""

    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None
        self.height = 1  # a new leaf node has height 1


class AVLTree:
    """Self-balancing BST with the four rotations."""

    def _height(self, node):
        return node.height if node is not None else 0

    def _balance_factor(self, node):
        """Left height minus right height. Allowed range is -1, 0, +1."""
        if node is None:
            return 0
        return self._height(node.left) - self._height(node.right)

    def _update_height(self, node):
        node.height = 1 + max(self._height(node.left), self._height(node.right))

    def _rotate_right(self, y):
        """Right rotation -- fixes the LL case (left subtree too tall)."""
        x = y.left
        middle = x.right
        x.right = y
        y.left = middle
        self._update_height(y)
        self._update_height(x)
        return x  # x is the new root of this subtree

    def _rotate_left(self, x):
        """Left rotation -- fixes the RR case (right subtree too tall)."""
        y = x.right
        middle = y.left
        y.left = x
        x.right = middle
        self._update_height(x)
        self._update_height(y)
        return y  # y is the new root of this subtree

    def insert(self, root, value):
        """Insert like a normal BST, then rebalance on the way back up."""
        if root is None:
            return Node(value)
        if value < root.value:
            root.left = self.insert(root.left, value)
        elif value > root.value:
            root.right = self.insert(root.right, value)
        else:
            return root  # duplicates ignored

        self._update_height(root)
        balance = self._balance_factor(root)

        # LL case: left-left heavy -> single right rotation.
        if balance > 1 and value < root.left.value:
            print(f"  LL rotation at {root.value}")
            return self._rotate_right(root)
        # RR case: right-right heavy -> single left rotation.
        if balance < -1 and value > root.right.value:
            print(f"  RR rotation at {root.value}")
            return self._rotate_left(root)
        # LR case: left-right heavy -> left rotation on the child,
        # then right rotation on the node.
        if balance > 1 and value > root.left.value:
            print(f"  LR rotation at {root.value}")
            root.left = self._rotate_left(root.left)
            return self._rotate_right(root)
        # RL case: right-left heavy -> right rotation on the child,
        # then left rotation on the node.
        if balance < -1 and value < root.right.value:
            print(f"  RL rotation at {root.value}")
            root.right = self._rotate_right(root.right)
            return self._rotate_left(root)

        return root  # already balanced, nothing to fix

    def inorder(self, root, result=None):
        """Left, node, right -- prints values in sorted order."""
        if result is None:
            result = []
        if root is not None:
            self.inorder(root.left, result)
            result.append(root.value)
            self.inorder(root.right, result)
        return result

    def is_balanced(self, root):
        """Check every node's balance factor is within -1..+1."""
        if root is None:
            return True
        if abs(self._balance_factor(root)) > 1:
            return False
        return self.is_balanced(root.left) and self.is_balanced(root.right)


if __name__ == "__main__":
    avl = AVLTree()
    root = None
    # These values are chosen to trigger different rotations.
    for value in [10, 20, 30, 40, 50, 25]:
        print(f"Inserting {value}...")
        root = avl.insert(root, value)

    print()
    print("Inorder (sorted):", avl.inorder(root))
    print("Root after balancing:", root.value)
    print("Tree height:", root.height)
    print("Is the tree balanced?", avl.is_balanced(root))

    # A second demo: inserting sorted values 1..7 would make a plain BST
    # a straight line of height 7; the AVL tree keeps it short.
    root2 = None
    for value in [1, 2, 3, 4, 5, 6, 7]:
        root2 = avl.insert(root2, value)
    print()
    print("Sorted insert 1..7 -> AVL height:", root2.height,
          "(a plain BST would have height 7)")
    print("Balanced?", avl.is_balanced(root2))
