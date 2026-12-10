/*
 * 47_prims_mst.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: Prim's algorithm finds a MINIMUM SPANNING TREE (MST) - the
 *       cheapest set of edges that connects ALL vertices together with
 *       no cycles. Think of laying the cheapest possible cable network
 *       that reaches every house.
 * WHY IT MATTERS: One of the two MST algorithms in Unit 5 (the other
 *       is Kruskal's, file 48) and a very common exam question. Used in
 *       network design, road laying and clustering.
 * HOW IT WORKS: Grow the tree one vertex at a time. Keep a set of
 *       vertices already in the tree. At each step, look at all edges
 *       from the tree to the outside and pick the CHEAPEST one; add its
 *       far vertex to the tree. Repeat until every vertex is in.
 *
 * Time complexity: O(V^2) with an adjacency matrix (this simple
 *       version); O(E log V) with a heap. Works only on connected graphs.
 */
#include <stdio.h>
#include <limits.h>

#define V 5                 /* vertices 0 to 4 */

/* Find the vertex NOT yet in the MST with the smallest key value
 * (cheapest edge connecting it to the tree). */
int minKey(int key[], int inMST[]) {
    int min = INT_MAX, minIndex = -1;
    for (int v = 0; v < V; v++) {
        if (inMST[v] == 0 && key[v] < min) {
            min = key[v];
            minIndex = v;
        }
    }
    return minIndex;
}

int main(void) {
    /* Weighted graph (0 = no edge). Example from the classic textbook:
     *   0-1: 2, 0-3: 6, 1-2: 3, 1-3: 8, 1-4: 5, 2-4: 7, 3-4: 9
     */
    int graph[V][V] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    /* parent[v] = the vertex that connects v to the MST.
     * key[v]    = the cheapest edge weight from v to the tree so far.
     * inMST[v]  = 1 once v has joined the tree. */
    int parent[V];
    int key[V];
    int inMST[V];

    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        inMST[i] = 0;
    }
    key[0] = 0;             /* start the tree at vertex 0 */
    parent[0] = -1;         /* root has no parent */

    printf("=== Prim's Minimum Spanning Tree ===\n");
    printf("Starting from vertex 0. At each step, add the cheapest edge\n");
    printf("from the tree to a vertex outside it.\n\n");

    /* The tree grows by one vertex per round; V-1 rounds add V-1 edges. */
    for (int count = 0; count < V - 1; count++) {
        int u = minKey(key, inMST);     /* cheapest vertex to add next */
        inMST[u] = 1;
        printf("  Added vertex %d (via edge %d-%d, weight %d)\n",
               u, parent[u], u, key[u]);

        /* Update the cheapest connection for every neighbour of u. */
        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && inMST[v] == 0 && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    printf("\nMinimum Spanning Tree edges:\n");
    int total = 0;
    for (int i = 1; i < V; i++) {
        printf("  %d - %d : weight %d\n", parent[i], i, graph[i][parent[i]]);
        total += graph[i][parent[i]];
    }
    printf("Total cost of MST: %d\n", total);
    return 0;
}
