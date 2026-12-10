"""
39. Huffman Coding
==================
What it is : A way to compress text: characters that appear often get short
    binary codes, and rare characters get longer codes -- so the total file
    becomes smaller. It is a lossless compression (nothing is lost).
Why it matters: AKTU KCS-301/BCS-301, Unit 4 (Trees). Huffman coding is the
    standard example of a greedy algorithm built on a binary tree, and it
    also appears in COA (data compression).
How it works: (1) Count how often each character appears. (2) Repeatedly
    take the two least frequent nodes, join them under a new parent whose
    frequency is their sum, and put the parent back in the pool -- until
    one tree remains. (3) Walk from the root: going left adds a '0' to the
    code, going right adds a '1'. Frequent characters end up near the top
    (short codes), rare ones deep down (long codes).
Time complexity: O(n log n) for building the tree with a heap, where n is
    the number of distinct characters. Space: O(n).
"""


import heapq


class HuffmanNode:
    """A node in the Huffman tree. Leaf nodes hold a character; internal
    nodes hold None and just join two smaller nodes together."""

    def __init__(self, freq, char=None, left=None, right=None):
        self.freq = freq
        self.char = char
        self.left = left
        self.right = right

    # heapq needs to compare nodes; we compare by frequency only.
    def __lt__(self, other):
        return self.freq < other.freq


def build_huffman_tree(frequencies):
    """Build the Huffman tree from a {character: frequency} dictionary."""
    # Start with one leaf node per character, kept in a min-heap so the
    # two smallest frequencies are always easy to take out.
    heap = [HuffmanNode(freq, char) for char, freq in frequencies.items()]
    heapq.heapify(heap)

    # Keep merging the two least frequent nodes until one tree is left.
    while len(heap) > 1:
        left = heapq.heappop(heap)   # smallest frequency
        right = heapq.heappop(heap)  # second smallest
        parent = HuffmanNode(left.freq + right.freq, None, left, right)
        heapq.heappush(heap, parent)
    return heap[0]  # the last remaining node is the root


def build_codes(node, prefix="", codes=None):
    """Walk the tree and record each character's code.

    Left edge adds '0', right edge adds '1'. A leaf node's prefix is its
    complete code.
    """
    if codes is None:
        codes = {}
    if node is None:
        return codes
    if node.char is not None:
        # A single-character text would give an empty code; use "0" instead.
        codes[node.char] = prefix if prefix else "0"
        return codes
    build_codes(node.left, prefix + "0", codes)
    build_codes(node.right, prefix + "1", codes)
    return codes


if __name__ == "__main__":
    # Frequencies from the classic textbook example.
    frequencies = {"a": 5, "b": 9, "c": 12, "d": 13, "e": 16, "f": 45}
    print("Character frequencies:", frequencies)

    root = build_huffman_tree(frequencies)
    codes = build_codes(root)

    print()
    print("Huffman codes (frequent characters get short codes):")
    for char in sorted(codes, key=lambda c: len(codes[c])):
        print(f"  {char!r}: {codes[char]}  (freq {frequencies[char]})")

    # How many bits does the message "abcdef" take with these codes?
    message = "abcdef"
    encoded = "".join(codes[ch] for ch in message)
    print()
    print(f"Message {message!r} encodes to: {encoded}")
    print(f"Bits used: {len(encoded)} (fixed 3-bit codes would need "
          f"{3 * len(message)} bits)")
