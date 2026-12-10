"""
46. Connected Components
========================
What it is : A connected component is a group of vertices that can all
    reach each other, with no edges to the rest of the graph. Counting
    components tells us how many separate "islands" a graph has.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). It answers
    questions like "is this network fully connected?" and "how many
    separate groups are there?" -- and it is a direct application of DFS.
How it works: Keep a visited set. Pick any unvisited vertex, run a DFS
    (or BFS) from it -- everything that DFS reaches is one component.
    Repeat with the next unvisited vertex until every vertex is visited.
    The number of DFS runs we needed is the number of components.
Time complexity: O(V + E) -- each vertex and edge is visited once overall.
    Space: O(V) for the visited set and recursion stack.
"""


def dfs_collect(adj_list, current, visited, component):
    """DFS from `current`, collecting every vertex it can reach."""
    visited.add(current)
    component.append(current)
    for neighbour in adj_list[current]:
        if neighbour not in visited:
            dfs_collect(adj_list, neighbour, visited, component)


def connected_components(adj_list):
    """Return a list of components; each component is a sorted list of
    vertices. `adj_list` maps each vertex to its list of neighbours."""
    visited = set()
    components = []
    for vertex in adj_list:
        if vertex not in visited:
            # A fresh unvisited vertex means a new component starts here.
            component = []
            dfs_collect(adj_list, vertex, visited, component)
            components.append(sorted(component))
    return components


if __name__ == "__main__":
    # A graph with three separate islands:
    #   Island 1: 0-1-2     Island 2: 3-4     Island 3: 5 (alone)
    adj_list = {
        0: [1],
        1: [0, 2],
        2: [1],
        3: [4],
        4: [3],
        5: [],
    }
    components = connected_components(adj_list)
    print("Number of connected components:", len(components))
    for i, component in enumerate(components, start=1):
        print(f"  Component {i}: {component}")
    print()
    print("Is the graph fully connected?",
          "Yes" if len(components) == 1 else "No -- it has separate islands.")
