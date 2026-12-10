"""
49. Dijkstra's Algorithm -- Shortest Path from a Source
========================================================
What it is : Given a weighted graph and a starting vertex, Dijkstra's
    algorithm finds the shortest (cheapest) path from the start to EVERY
    other vertex -- the idea behind GPS route planning.
Why it matters: AKTU KCS-301/BCS-301, Unit 5 (Graphs). It is the most
    important shortest-path algorithm in the syllabus, and a very common
    exam question (often solved step by step in a table).
How it works: Keep a "best distance so far" for every vertex (infinity
    at first, 0 for the start). Repeatedly pick the unvisited vertex with
    the smallest distance -- that distance is now final, because any other
    route to it would have to go through a vertex at least as far away.
    Then "relax" its edges: if going through this vertex gives a neighbour
    a shorter route, update the neighbour's distance.
Time complexity: O(V^2) with the simple list-based version here;
    O((V + E) log V) with a heap. Space: O(V).
    Limitation: all edge weights must be non-negative.
"""


def dijkstra(adj_list, start):
    """Return (distances, previous) where distances[v] is the shortest
    distance from `start` to v, and previous[v] is the vertex before v on
    that shortest path (None for the start / unreachable vertices).
    `adj_list` maps u -> [(v, weight), ...]."""
    num_vertices = len(adj_list)
    INF = float("inf")
    distance = {v: INF for v in adj_list}  # best distance known so far
    previous = {v: None for v in adj_list}
    visited = set()
    distance[start] = 0

    for _ in range(num_vertices):
        # Pick the unvisited vertex with the smallest known distance.
        unvisited = [v for v in adj_list if v not in visited]
        current = min(unvisited, key=lambda v: distance[v])
        if distance[current] == INF:
            break  # remaining vertices are unreachable
        visited.add(current)
        # Relax: try to improve each neighbour's route via `current`.
        for neighbour, weight in adj_list[current]:
            new_dist = distance[current] + weight
            if new_dist < distance[neighbour]:
                distance[neighbour] = new_dist
                previous[neighbour] = current
    return distance, previous


def shortest_path(previous, start, target):
    """Rebuild the shortest path from `start` to `target` by walking the
    `previous` links backwards from the target."""
    path = []
    current = target
    while current is not None:
        path.append(current)
        current = previous[current]
    path.reverse()
    return path if path and path[0] == start else []


if __name__ == "__main__":
    # Weighted graph (same shape as files 47-48, different weights):
    #   0--10--1--1--3
    #   |     /|     |
    #   5    2 |     4
    #   |   /  |     |
    #   2--3---9     6
    adj_list = {
        0: [(1, 10), (2, 5)],
        1: [(0, 10), (2, 2), (3, 1)],
        2: [(0, 5), (1, 2), (3, 9), (4, 2)],
        3: [(1, 1), (2, 9), (4, 4)],
        4: [(2, 2), (3, 4)],
    }
    distances, previous = dijkstra(adj_list, start=0)
    print("Shortest distances from vertex 0:")
    for vertex in sorted(distances):
        print(f"  0 -> {vertex}: {distances[vertex]}  "
              f"via path {shortest_path(previous, 0, vertex)}")
    print()
    print("Note: 0 -> 1 is 7 via 0-2-1, NOT the direct edge of weight 10.")
    print("Dijkstra found the cheaper indirect route.")
