"""
50. Warshall's Algorithm -- Transitive Closure
===============================================
What it is : Given a directed graph, its transitive closure answers the
    question "can I reach vertex j from vertex i (by any number of steps)?"
    for EVERY pair (i, j). Warshall's algorithm computes this reachability
    table from the adjacency matrix.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). It is the standard
    syllabus algorithm for reachability, and it is also the same dynamic
    programming idea behind Floyd-Warshall (shortest paths).
How it works: Start with the adjacency matrix R (R[i][j] = 1 if there is
    a DIRECT edge i -> j, plus 1s on the diagonal: every vertex reaches
    itself). Then, for each intermediate vertex k in turn, ask: "is there
    a path i -> j that goes through k?" That is true exactly when
    R[i][k] and R[k][j] are both true. So R[i][j] = R[i][j] or
    (R[i][k] and R[k][j]). After all k, R holds every reachable pair.
Time complexity: O(V^3) -- three nested loops. Space: O(V^2) for the table.
"""


def warshall(adj_matrix):
    """Return the transitive closure of the graph given by `adj_matrix`
    (a list of lists of 0/1). The result is a new matrix where
    result[i][j] == 1 means "j is reachable from i"."""
    n = len(adj_matrix)
    # Copy the matrix and add 1s on the diagonal (each vertex reaches itself).
    reach = [row[:] for row in adj_matrix]
    for i in range(n):
        reach[i][i] = 1

    # For each intermediate vertex k, allow paths that pass through k.
    for k in range(n):
        for i in range(n):
            # Small shortcut: if i cannot even reach k, nothing changes
            # for this row in this round.
            if reach[i][k] == 0:
                continue
            for j in range(n):
                if reach[k][j] == 1:
                    reach[i][j] = 1
    return reach


def print_matrix(matrix, title):
    """Print a 0/1 matrix with row/column labels."""
    n = len(matrix)
    print(title)
    print("    " + "  ".join(str(v) for v in range(n)))
    for i, row in enumerate(matrix):
        print(f"  {i}: " + "  ".join(str(x) for x in row))


if __name__ == "__main__":
    # Directed graph (4 vertices):
    #   0 -> 1 -> 2 -> 3, plus an edge 3 -> 1 (a cycle 1-2-3-1).
    # So 0 can reach everyone; 1, 2, 3 can reach each other but not 0.
    adj_matrix = [
        [0, 1, 0, 0],
        [0, 0, 1, 0],
        [0, 0, 0, 1],
        [0, 1, 0, 0],
    ]
    print_matrix(adj_matrix, "Adjacency matrix (direct edges only):")
    print()
    closure = warshall(adj_matrix)
    print_matrix(closure, "Transitive closure (all reachable pairs):")
    print()
    print("Reading the closure:")
    print("  Vertex 0 reaches:", [j for j in range(4) if closure[0][j] == 1])
    print("  Vertex 1 reaches:", [j for j in range(4) if closure[1][j] == 1])
    print("  Vertex 2 reaches:", [j for j in range(4) if closure[2][j] == 1])
    print("  Vertex 3 reaches:", [j for j in range(4) if closure[3][j] == 1])
    print("  Can 0 reach 3? (indirect path 0->1->2->3):",
          "Yes" if closure[0][3] else "No")
    print("  Can 1 reach 0?", "Yes" if closure[1][0] else "No")
