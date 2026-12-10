"""
41. B-Tree
==========
What it is : A balanced search tree where each node can hold MANY keys and
    MANY children (not just two). It stays perfectly balanced: every leaf
    sits at the same depth. B-trees are what databases and file systems use
    to store indexes on disk.
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). It is the syllabus's
    example of a multi-way tree, and insert-with-split is a standard exam
    question.
How it works: A B-tree of minimum degree t keeps every node (except the
    root) holding between t-1 and 2t-1 keys. When a node fills up during
    insert, we "split" it into two halves and push the middle key up to
    the parent. Splitting keeps the tree balanced and shallow.
Time complexity: O(log n) for search/insert (the tree is very shallow
    because each node fans out widely). Space: O(n).
    This demo uses minimum degree t = 2 (so each node holds at most 3 keys).
"""


class BTreeNode:
    """One B-tree node: a list of keys and a list of child nodes."""

    def __init__(self, leaf=True):
        self.keys = []       # keys stored in this node, kept sorted
        self.children = []   # child nodes; empty if this is a leaf
        self.leaf = leaf


class BTree:
    """B-tree with minimum degree t (each node holds at most 2t-1 keys)."""

    def __init__(self, t=2):
        self.t = t
        self.root = BTreeNode(leaf=True)

    def search(self, key, node=None):
        """Return True if `key` is in the tree, else False."""
        if node is None:
            node = self.root
        # Find the first key in this node that is >= the search key.
        i = 0
        while i < len(node.keys) and key > node.keys[i]:
            i += 1
        if i < len(node.keys) and key == node.keys[i]:
            return True
        if node.leaf:
            return False  # reached a leaf without finding it
        return self.search(key, node.children[i])

    def _split_child(self, parent, index):
        """Split parent's full child at `index` into two nodes.

        The child holds 2t-1 keys. Its middle key moves UP into the parent,
        the left half stays, and the right half becomes a new node.
        """
        t = self.t
        full = parent.children[index]
        new_node = BTreeNode(leaf=full.leaf)
        # Middle key goes up to the parent (at position `index`).
        parent.keys.insert(index, full.keys[t - 1])
        # Right half of the keys becomes the new node's keys.
        new_node.keys = full.keys[t:]
        full.keys = full.keys[:t - 1]
        # If it was not a leaf, the right half of the children moves too.
        if not full.leaf:
            new_node.children = full.children[t:]
            full.children = full.children[:t]
        parent.children.insert(index + 1, new_node)

    def _insert_non_full(self, node, key):
        """Insert `key` into a node that is guaranteed not to be full."""
        i = len(node.keys) - 1
        if node.leaf:
            # Slide bigger keys right to make room, then drop the key in.
            node.keys.append(None)
            while i >= 0 and key < node.keys[i]:
                node.keys[i + 1] = node.keys[i]
                i -= 1
            node.keys[i + 1] = key
        else:
            # Find the child this key belongs in.
            while i >= 0 and key < node.keys[i]:
                i -= 1
            i += 1
            # If that child is full, split it first so we can go down safely.
            if len(node.children[i].keys) == 2 * self.t - 1:
                self._split_child(node, i)
                if key > node.keys[i]:
                    i += 1
            self._insert_non_full(node.children[i], key)

    def insert(self, key):
        """Insert `key` into the tree (duplicates are ignored)."""
        if self.search(key):
            print(f"  {key} already present, skipping.")
            return
        root = self.root
        if len(root.keys) == 2 * self.t - 1:
            # Root is full: grow a new root and split the old one below it.
            new_root = BTreeNode(leaf=False)
            new_root.children.append(root)
            self._split_child(new_root, 0)
            self.root = new_root
        self._insert_non_full(self.root, key)

    def display(self, node=None, level=0):
        """Print the tree level by level so the shape is visible."""
        if node is None:
            node = self.root
        print("  " * level + f"Level {level}: {node.keys}")
        for child in node.children:
            self.display(child, level + 1)


if __name__ == "__main__":
    tree = BTree(t=2)  # each node holds at most 3 keys
    values = [10, 20, 5, 6, 12, 30, 7, 17]
    for value in values:
        print(f"Inserting {value}...")
        tree.insert(value)
    print()
    print("B-tree structure (t = 2):")
    tree.display()
    print()
    print("Search 6: ", tree.search(6))
    print("Search 15:", tree.search(15))
    print("Search 30:", tree.search(30))
