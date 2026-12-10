"""
45. Depth-First Search (DFS) -- Recursive
==========================================
What it is : A way to visit every vertex of a graph by going as DEEP as
    possible first: follow one path to its end, backtrack, then try the
    next branch -- like exploring a maze by always turning down the first
    corridor you see.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). DFS is the basis
    for finding connected components, detecting cycles, and topological
    sorting. It is the natural partner (and contrast) to BFS.
How it works: Recursion does the backtracking for us. Visit a vertex,
    mark it visited, then recursively DFS each unvisited neighbour. When
    a vertex has no unvisited neighbours left, the recursion returns and
    the caller continues with its next neighbour.
Time complexity: O(V + E) -- each vertex and each edge is handled once.
    Space: O(V) for the visited set plus O(h) recursion stack, where h is
    the depth of the longest path explored.
"""


def dfs_recursive(adj_list, current, visited, order):
    """Visit `current` and everything reachable from it, depth-first."""
    visited.add(current)
    order.append(current)
    # Dive into each unvisited neighbour before coming back.
    for neighbour in adj_list[current]:
        if neighbour not in visited:
            dfs_recursive(adj_list, neighbour, visited, order)


def dfs(adj_list, start):
    """Return the vertices in DFS order, starting from `start`.

    `adj_list` is an adjacency list: adj_list[v] = list of v's neighbours.
    """
    visited = set()
    order = []
    dfs_recursive(adj_list, start, visited, order)
    return order


if __name__ == "__main__":
    # Same graph as files 43-44:
    #   0 --- 1 --- 3
    #   |     |     |
    #   2 --- 4 --- 5
    adj_list = {
        0: [1, 2],
        1: [0, 3, 4],
        2: [0, 4],
        3: [1, 5],
        4: [1, 2, 5],
        5: [3, 4],
    }
    print("DFS order starting from 0:", dfs(adj_list, 0))
    print("DFS order starting from 3:", dfs(adj_list, 3))
    print()
    print("Compare with BFS from 0: [0, 1, 2, 3, 4, 5]")
    print("DFS goes deep first (0 -> 1 -> 3 -> 5 -> 4 -> 2),")
    print("while BFS goes level by level.")
