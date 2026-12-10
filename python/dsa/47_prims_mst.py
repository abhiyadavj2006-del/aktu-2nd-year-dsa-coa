"""
47. Prim's Algorithm -- Minimum Spanning Tree (MST)
====================================================
What it is : A minimum spanning tree connects ALL vertices of a weighted
    graph with the smallest possible total edge weight -- like laying the
    cheapest possible network of cables that still reaches every building.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). Prim's and Kruskal's
    are the two standard MST algorithms in the syllabus; both are greedy
    algorithms and both are exam favourites.
How it works: Grow ONE tree, starting from any vertex. Keep a set of
    vertices already in the tree. At each step, look at all edges from the
    tree to the outside and add the CHEAPEST one (and its new vertex) to
    the tree. Repeat until every vertex is in. Because we always take the
    cheapest safe edge, the total is minimal.
Time complexity: O(V^2) with the simple list-based version here (no heap);
    O(E log V) with a heap. Space: O(V).
    Note: the graph must be connected, otherwise no spanning tree exists.
"""


def prim_mst(adj_list, start=0):
    """Return (mst_edges, total_weight) for the graph given as an adjacency
    list of (neighbour, weight) pairs: adj_list[u] = [(v, w), ...]."""
    num_vertices = len(adj_list)
    in_tree = {start}        # vertices already joined to the MST
    mst_edges = []           # (u, v, weight) edges chosen so far
    total_weight = 0

    # Keep growing until every vertex is in the tree.
    while len(in_tree) < num_vertices:
        cheapest = None  # (weight, u, v): cheapest edge leaving the tree
        # Look at every edge from a tree vertex to an outside vertex.
        for u in in_tree:
            for v, weight in adj_list[u]:
                if v not in in_tree:
                    if cheapest is None or weight < cheapest[0]:
                        cheapest = (weight, u, v)
        if cheapest is None:
            # No edge leaves the tree: the graph is disconnected.
            print("Graph is disconnected -- no spanning tree exists.")
            return mst_edges, total_weight
        weight, u, v = cheapest
        mst_edges.append((u, v, weight))
        total_weight += weight
        in_tree.add(v)
        print(f"  Added edge {u} - {v} (weight {weight})")
    return mst_edges, total_weight


if __name__ == "__main__":
    # Weighted graph (5 vertices, undirected):
    #   0--4--1--8--3
    #   |    /|     |
    #   8   2 |     7
    #   |  /  |     |
    #   2--4--4     9
    #   (edges listed once below; both directions are stored)
    adj_list = {
        0: [(1, 4), (2, 8)],
        1: [(0, 4), (2, 2), (3, 8)],
        2: [(0, 8), (1, 2), (3, 4), (4, 9)],
        3: [(1, 8), (2, 4), (4, 7)],
        4: [(2, 9), (3, 7)],
    }
    print("Prim's MST starting from vertex 0:")
    edges, total = prim_mst(adj_list, start=0)
    print()
    print("MST edges:", edges)
    print("Total weight of MST:", total)
    print("Expected: edges (0-1: 4), (1-2: 2), (2-3: 4), (3-4: 7) = 17")
