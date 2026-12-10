"""
43. Graph Representations: Adjacency Matrix and Adjacency List
================================================================
What it is : Two ways to store the same graph in memory. A graph is a set
    of vertices (nodes) joined by edges. The adjacency MATRIX is a table:
    matrix[i][j] = 1 means "there is an edge from i to j". The adjacency
    LIST keeps, for each vertex, a list of its neighbours.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). Every graph
    algorithm starts by choosing a representation, and exams often ask
    you to convert one into the other.
How it works: We build both forms for the same small undirected graph.
    The matrix answers "is there an edge between u and v?" in O(1) but
    uses O(V^2) space. The list uses only O(V + E) space and is better
    for sparse graphs (few edges), but checking one edge costs O(degree).
Time complexity: Building either form takes O(V + E). Space: matrix O(V^2),
    list O(V + E).
"""


class Graph:
    """An undirected graph stored BOTH ways: matrix and list."""

    def __init__(self, num_vertices):
        self.num_vertices = num_vertices
        # Matrix: a V x V table of 0s; matrix[u][v] = 1 means edge u-v.
        self.matrix = [[0] * num_vertices for _ in range(num_vertices)]
        # List: one neighbour-list per vertex.
        self.adj_list = [[] for _ in range(num_vertices)]

    def add_edge(self, u, v):
        """Add an undirected edge between u and v (both directions)."""
        self.matrix[u][v] = 1
        self.matrix[v][u] = 1
        self.adj_list[u].append(v)
        self.adj_list[v].append(u)

    def has_edge(self, u, v):
        """O(1) edge check using the matrix."""
        return self.matrix[u][v] == 1

    def neighbours(self, u):
        """Return u's neighbours from the adjacency list."""
        return self.adj_list[u]

    def display_matrix(self):
        print("Adjacency matrix (rows/cols = vertices 0..%d):"
              % (self.num_vertices - 1))
        print("    " + "  ".join(str(v) for v in range(self.num_vertices)))
        for i, row in enumerate(self.matrix):
            print(f"  {i}: " + "  ".join(str(x) for x in row))

    def display_list(self):
        print("Adjacency list:")
        for v in range(self.num_vertices):
            neighbours = ", ".join(str(n) for n in self.adj_list[v])
            print(f"  {v} -> [{neighbours}]")


if __name__ == "__main__":
    # The same graph in both forms:
    #   0 --- 1 --- 3
    #   |     |     |
    #   2 --- 4 --- 5   (edges: 0-1, 0-2, 1-3, 1-4, 2-4, 3-5, 4-5)
    graph = Graph(6)
    for u, v in [(0, 1), (0, 2), (1, 3), (1, 4), (2, 4), (3, 5), (4, 5)]:
        graph.add_edge(u, v)

    graph.display_matrix()
    print()
    graph.display_list()
    print()
    print("Is there an edge 0-1?", graph.has_edge(0, 1))
    print("Is there an edge 0-3?", graph.has_edge(0, 3))
    print("Neighbours of 1:", graph.neighbours(1))
    print("Degree of vertex 4 (list length):", len(graph.neighbours(4)))
