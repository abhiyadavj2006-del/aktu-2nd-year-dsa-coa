"""
35. Binary Tree Traversals (Linked Representation)
===================================================
What it is : A binary tree built from linked nodes (each node has a value,
    a left pointer and a right pointer), with the three classic ways of
    visiting every node: inorder, preorder and postorder.
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). Traversals are the
    foundation of almost every tree question -- if you can traverse, you
    can search, count, print and rebuild trees.
How it works: Each traversal is a small recursive recipe that differs only
    in WHEN the node itself is visited: inorder visits it in the middle
    (left, node, right), preorder first (node, left, right), postorder
    last (left, right, node).
Time complexity: O(n) for every traversal -- each node is visited once.
    Space: O(h) for the recursion stack, where h is the tree height.
"""


class Node:
    """One node of the tree: a value plus links to left and right children."""

    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None


class BinaryTree:
    """A binary tree with the three standard recursive traversals."""

    def __init__(self, root=None):
        self.root = root

    def inorder(self, node, result=None):
        """Left, node, right. For a BST this prints values in sorted order."""
        if result is None:
            result = []
        if node is not None:
            self.inorder(node.left, result)
            result.append(node.value)
            self.inorder(node.right, result)
        return result

    def preorder(self, node, result=None):
        """Node, left, right. Useful for copying or printing the tree shape."""
        if result is None:
            result = []
        if node is not None:
            result.append(node.value)
            self.preorder(node.left, result)
            self.preorder(node.right, result)
        return result

    def postorder(self, node, result=None):
        """Left, right, node. Useful for deleting the tree or evaluating
        an expression tree (children first, then the operator)."""
        if result is None:
            result = []
        if node is not None:
            self.postorder(node.left, result)
            self.postorder(node.right, result)
            result.append(node.value)
        return result

    def height(self, node):
        """Height = number of edges on the longest path down to a leaf."""
        if node is None:
            return -1  # empty tree has height -1; a single node has height 0
        return 1 + max(self.height(node.left), self.height(node.right))

    def count_nodes(self, node):
        """Count every node in the (sub)tree."""
        if node is None:
            return 0
        return 1 + self.count_nodes(node.left) + self.count_nodes(node.right)


def build_demo_tree():
    """Build this tree by hand (same shape as file 34, for easy comparison):
            1
          /   \\
         2     3
        / \\   /
       4   5 6
    """
    root = Node(1)
    root.left = Node(2)
    root.right = Node(3)
    root.left.left = Node(4)
    root.left.right = Node(5)
    root.right.left = Node(6)
    return BinaryTree(root)


if __name__ == "__main__":
    tree = build_demo_tree()
    print("Inorder   (left, root, right):", tree.inorder(tree.root))
    print("Preorder  (root, left, right):", tree.preorder(tree.root))
    print("Postorder (left, right, root):", tree.postorder(tree.root))
    print("Height of tree:", tree.height(tree.root))
    print("Number of nodes:", tree.count_nodes(tree.root))
