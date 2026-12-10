/*
 * 49_dijkstra_shortest_path.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: Dijkstra's algorithm finds the SHORTEST path (smallest total
 *       weight) from ONE source vertex to every other vertex. It is the
 *       algorithm behind GPS route planning.
 * WHY IT MATTERS: The most important shortest-path algorithm in Unit 5
 *       and a guaranteed exam question. It is also the step up from BFS
 *       (file 44): BFS finds the fewest EDGES, Dijkstra finds the
 *       smallest total WEIGHT.
 * HOW IT WORKS: Keep dist[v] = best distance found so far from the
 *       source. Repeatedly pick the unvisited vertex with the smallest
 *       dist (it is now final - no shorter route to it can exist), then
 *       RELAX its edges: if going through it gives a neighbour a
 *       shorter route, update the neighbour's dist.
 *       Works only when all weights are non-negative.
 *
 * Time complexity: O(V^2) with an adjacency matrix (this simple version);
 *       O(E log V) with a heap.
 */
#include <stdio.h>
#include <limits.h>

#define V 5                 /* vertices 0 to 4 */

/* Pick the unvisited vertex with the smallest distance so far. */
int minDistance(int dist[], int visited[]) {
    int min = INT_MAX, minIndex = -1;
    for (int v = 0; v < V; v++) {
        if (visited[v] == 0 && dist[v] <= min) {
            min = dist[v];
            minIndex = v;
        }
    }
    return minIndex;
}

int main(void) {
    /* Weighted graph (0 = no edge). Example from the classic textbook:
     *   0-1: 10, 0-3: 5, 1-2: 1, 1-3: 2, 2-4: 4, 3-1: 3, 3-2: 9,
     *   3-4: 2, 4-0: 7, 4-2: 6
     */
    int graph[V][V] = {
        {0, 10, 0, 5, 0},
        {0, 0, 1, 2, 0},
        {0, 0, 0, 0, 4},
        {0, 3, 9, 0, 2},
        {7, 0, 6, 0, 0}
    };
    int source = 0;

    int dist[V];            /* dist[v] = shortest distance found so far */
    int visited[V];         /* 1 = shortest distance to v is final */

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
    }
    dist[source] = 0;       /* distance from the source to itself is 0 */

    printf("=== Dijkstra's Shortest Path (from vertex %d) ===\n\n", source);

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited);
        visited[u] = 1;     /* u's shortest distance is now final */
        printf("  Finalised vertex %d, shortest distance = %d\n", u, dist[u]);

        /* Relax every edge from u: can we reach v cheaper via u? */
        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && visited[v] == 0 &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("\nShortest distances from vertex %d:\n", source);
    for (int i = 0; i < V; i++)
        printf("  Vertex %d : %d\n", i, dist[i]);
    printf("\nExample: 0 -> 3 -> 1 -> 2 costs 5 + 3 + 1 = 9, which beats\n");
    printf("the direct 0 -> 1 edge (10). Dijkstra finds such shortcuts.\n");
    return 0;
}
