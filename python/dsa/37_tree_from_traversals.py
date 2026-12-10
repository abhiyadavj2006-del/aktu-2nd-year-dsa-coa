"""
37. Build a Binary Tree from Inorder + Preorder Traversals
===========================================================
What it is : Given two traversal lists of the same tree -- inorder and
    preorder -- rebuild the original tree, node by node.
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). This is a favourite
    exam question because it proves you really understand what the two
    traversals mean.
How it works: Preorder always starts with the root, so the first preorder
    element IS the root. In inorder, everything left of the root belongs to
    the left subtree and everything right of it to the right subtree. Split
    both lists at that point and rebuild each side the same way (recursion).
    Preorder alone or inorder alone cannot rebuild a tree -- you need both.
Time complexity: O(n) with a hash map for quick lookups (naive search in
    the inorder list each time would be O(n^2)). Space: O(n) for the map
    plus O(h) recursion stack.
"""


class Node:
    """One tree node: a value plus links to left and right children."""

    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None


def build_tree(inorder, preorder):
    """Rebuild the tree from its inorder and preorder lists. Returns root."""
    # A map from value -> its position in the inorder list, so we can find
    # the root's split point instantly instead of scanning every time.
    inorder_index = {value: i for i, value in enumerate(inorder)}
    # `pre_index` counts how far we have walked through the preorder list.
    # A list is used (not a plain int) so the nested function can update it.
    pre_index = [0]

    def build(in_start, in_end):
        """Build the subtree whose inorder values live in [in_start, in_end]."""
        if in_start > in_end:
            return None  # empty range means no subtree here
        # The next preorder element is the root of this subtree.
        root_value = preorder[pre_index[0]]
        pre_index[0] += 1
        root = Node(root_value)
        # Find the root in inorder: left side = left subtree, right = right.
        split = inorder_index[root_value]
        root.left = build(in_start, split - 1)
        root.right = build(split + 1, in_end)
        return root

    return build(0, len(inorder) - 1)


def inorder_traversal(root, result=None):
    """Left, node, right -- should match the input inorder list."""
    if result is None:
        result = []
    if root is not None:
        inorder_traversal(root.left, result)
        result.append(root.value)
        inorder_traversal(root.right, result)
    return result


def preorder_traversal(root, result=None):
    """Node, left, right -- should match the input preorder list."""
    if result is None:
        result = []
    if root is not None:
        result.append(root.value)
        preorder_traversal(root.left, result)
        preorder_traversal(root.right, result)
    return result


if __name__ == "__main__":
    # Traversals of this tree:
    #         1
    #       /   \
    #      2     3
    #     / \   /
    #    4   5 6
    inorder = [4, 2, 5, 1, 6, 3]
    preorder = [1, 2, 4, 5, 3, 6]
    print("Given inorder: ", inorder)
    print("Given preorder:", preorder)

    root = build_tree(inorder, preorder)

    print("Rebuilt tree inorder: ", inorder_traversal(root), "(matches input)")
    print("Rebuilt tree preorder:", preorder_traversal(root), "(matches input)")
    print("Root of rebuilt tree:", root.value)
    print("Root's left child:", root.left.value, "| right child:", root.right.value)
