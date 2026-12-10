"""
44. Breadth-First Search (BFS)
===============================
What it is : A way to visit every vertex of a graph level by level: first
    the start vertex, then all its neighbours, then the neighbours' neighbours,
    and so on -- like ripples spreading out from a stone dropped in water.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). BFS finds the
    SHORTEST path (fewest edges) in an unweighted graph, and it is the
    standard tool for "how many steps away is X?" questions.
How it works: Use a QUEUE (first in, first out). Put the start vertex in
    the queue and mark it visited. Repeatedly take the front vertex out,
    visit it, and push all its unvisited neighbours to the back of the
    queue. A visited set stops us from looping forever on cycles.
Time complexity: O(V + E) -- each vertex and each edge is handled once.
    Space: O(V) for the queue and the visited set.
"""


from collections import deque


def bfs(adj_list, start):
    """Return the vertices in BFS order, starting from `start`.

    `adj_list` is an adjacency list: adj_list[v] = list of v's neighbours.
    """
    visited = {start}          # vertices we have already queued
    queue = deque([start])     # FIFO queue: take from the front
    order = []                 # the order in which vertices are visited
    while queue:
        current = queue.popleft()   # take the oldest waiting vertex
        order.append(current)
        # Queue every neighbour we have not seen yet.
        for neighbour in adj_list[current]:
            if neighbour not in visited:
                visited.add(neighbour)
                queue.append(neighbour)
    return order


def bfs_distances(adj_list, start):
    """Return {vertex: distance in edges from `start`} for all reachable
    vertices. BFS visits level by level, so the first time we reach a
    vertex is via the shortest path to it."""
    distance = {start: 0}
    queue = deque([start])
    while queue:
        current = queue.popleft()
        for neighbour in adj_list[current]:
            if neighbour not in distance:
                distance[neighbour] = distance[current] + 1
                queue.append(neighbour)
    return distance


if __name__ == "__main__":
    # Same graph as file 43:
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
    print("BFS order starting from 0:", bfs(adj_list, 0))
    print("BFS order starting from 3:", bfs(adj_list, 3))
    print()
    print("Shortest distances (in edges) from vertex 0:")
    for vertex, dist in sorted(bfs_distances(adj_list, 0).items()):
        print(f"  0 -> {vertex}: {dist} edge(s)")
