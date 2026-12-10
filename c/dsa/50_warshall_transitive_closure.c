/*
 * 50_warshall_transitive_closure.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: Warshall's algorithm computes the TRANSITIVE CLOSURE of a graph:
 *       a table that answers "can I reach vertex j from vertex i?" for
 *       EVERY pair (i, j) - including routes that go through other
 *       vertices. If there is any path from i to j, closure[i][j] = 1.
 * WHY IT MATTERS: The final algorithm of Unit 5. It turns "is there an
 *       edge?" into "is there a PATH?" - the idea behind reachability in
 *       maps, dependency graphs and databases.
 * HOW IT WORKS: Start with the adjacency matrix. Then, for each vertex
 *       k in turn, ask: "does going THROUGH k create a new route?"
 *       closure[i][j] becomes 1 if closure[i][k] AND closure[k][j] are
 *       both 1. After trying every k, every indirect route has been
 *       found. (This is the same triple-loop idea as Floyd-Warshall,
 *       but with 0/1 instead of distances.)
 *
 * Time complexity: O(V^3) - three nested loops over the vertices.
 */
#include <stdio.h>

#define V 4                 /* vertices 0 to 3 */

void printMatrix(int matrix[V][V]) {
    printf("      ");
    for (int j = 0; j < V; j++)
        printf("%d ", j);
    printf("\n");
    for (int i = 0; i < V; i++) {
        printf("   %d: ", i);
        for (int j = 0; j < V; j++)
            printf("%d ", matrix[i][j]);
        printf("\n");
    }
}

int main(void) {
    /* Directed graph (edges only go one way):
     *   0 -> 1, 1 -> 2, 2 -> 0, 2 -> 3
     * Note: 0 cannot reach 3 directly - only via 1 and 2. */
    int closure[V][V] = {
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {1, 0, 0, 1},
        {0, 0, 0, 0}
    };

    printf("=== Warshall's Algorithm - Transitive Closure ===\n");
    printf("Directed graph: 0->1, 1->2, 2->0, 2->3\n\n");
    printf("Adjacency matrix (direct edges only):\n");
    printMatrix(closure);

    /* Warshall's algorithm: for each intermediate vertex k, add every
     * route that goes through k. */
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                /* i can reach j if it could already, OR via k. */
                closure[i][j] = closure[i][j] || (closure[i][k] && closure[k][j]);
            }
        }
        printf("\nAfter allowing routes through vertex %d:\n", k);
        printMatrix(closure);
    }

    printf("\nTransitive closure (1 = reachable by some path):\n");
    printMatrix(closure);

    printf("\nReading the result:\n");
    printf("  0 can reach 3 (0->1->2->3) even though there is no direct edge.\n");
    printf("  0 can reach 0 (0->1->2->0, a cycle), 1 can reach 3, 2 can reach 1.\n");
    printf("  3 can reach nobody - it has no outgoing edges.\n");
    return 0;
}
