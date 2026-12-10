"""
48. Kruskal's Algorithm -- Minimum Spanning Tree (MST)
=======================================================
What it is : Another way to build a minimum spanning tree: sort ALL edges
    by weight, then add them one by one from cheapest to most expensive,
    skipping any edge that would form a cycle.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). Kruskal's is the
    second standard MST algorithm, and its cycle check uses the Union-Find
    (disjoint set) data structure -- a useful structure in its own right.
How it works: (1) Sort the edges by weight. (2) Take the cheapest edge
    that connects two DIFFERENT groups (sets) and join those groups.
    Union-Find tracks the groups: `find` tells us which group a vertex is
    in, `union` merges two groups. If both ends of an edge are already in
    the same group, the edge would make a cycle, so we skip it.
Time complexity: O(E log E) -- sorting the edges dominates.
    Space: O(V) for the Union-Find parent/rank lists.
"""


class UnionFind:
    """Disjoint-set structure: tracks which group each vertex belongs to.

    `find` uses path compression (a vertex points straight at its group's
    root after the first lookup) and `union` uses union-by-rank (the
    shorter tree hangs under the taller one), so both stay nearly O(1).
    """

    def __init__(self, n):
        self.parent = list(range(n))  # each vertex starts in its own group
        self.rank = [0] * n           # rough height of each group's tree

    def find(self, x):
        """Return the group representative (root) of vertex x."""
        if self.parent[x] != x:
            # Path compression: point x directly at the root.
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]

    def union(self, x, y):
        """Merge the groups of x and y. Returns False if already one group."""
        root_x = self.find(x)
        root_y = self.find(y)
        if root_x == root_y:
            return False  # same group: joining them would make a cycle
        # Attach the shorter tree under the taller one.
        if self.rank[root_x] < self.rank[root_y]:
            self.parent[root_x] = root_y
        elif self.rank[root_x] > self.rank[root_y]:
            self.parent[root_y] = root_x
        else:
            self.parent[root_y] = root_x
            self.rank[root_x] += 1
        return True


def kruskal_mst(num_vertices, edges):
    """Return (mst_edges, total_weight).

    `edges` is a list of (u, v, weight) tuples for an undirected graph.
    """
    # Step 1: sort all edges from cheapest to most expensive.
    edges = sorted(edges, key=lambda e: e[2])
    uf = UnionFind(num_vertices)
    mst_edges = []
    total_weight = 0
    # Step 2: take edges in order, keeping only the ones that join
    # two different groups (i.e. the ones that do NOT make a cycle).
    for u, v, weight in edges:
        if uf.union(u, v):
            mst_edges.append((u, v, weight))
            total_weight += weight
            print(f"  Added edge {u} - {v} (weight {weight})")
        else:
            print(f"  Skipped edge {u} - {v} (weight {weight}): would form a cycle")
        if len(mst_edges) == num_vertices - 1:
            break  # a spanning tree always has exactly V-1 edges
    return mst_edges, total_weight


if __name__ == "__main__":
    # Same weighted graph as file 47, as a flat edge list.
    edges = [
        (0, 1, 4), (0, 2, 8), (1, 2, 2), (1, 3, 8),
        (2, 3, 4), (2, 4, 9), (3, 4, 7),
    ]
    print("Kruskal's MST (edges sorted by weight):")
    mst_edges, total = kruskal_mst(5, edges)
    print()
    print("MST edges:", mst_edges)
    print("Total weight of MST:", total)
    print("Expected total: 17 (same MST weight as Prim's)")
