/*
 * 46_connected_components.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: Find the CONNECTED COMPONENTS of a graph - the groups of
 *       vertices that are joined to each other by paths, with no edges
 *       between different groups. (Think of islands: vertices on the
 *       same island can reach each other, vertices on different islands
 *       cannot.)
 * WHY IT MATTERS: A direct application of DFS/BFS from Unit 5 and a
 *       common exam question. It answers "is this graph connected?" and
 *       "how many separate pieces does it have?" - useful in networks,
 *       maps and social graphs.
 * HOW IT WORKS: Run DFS from vertex 0 - everything it reaches is
 *       component 1. Then find the first vertex still unvisited and
 *       run DFS from it - that is component 2. Repeat until every
 *       vertex belongs to a component. This builds directly on the DFS
 *       of file 45.
 *
 * Time complexity: O(V + E) - each vertex and edge is touched once.
 */
#include <stdio.h>

#define V 8                 /* vertices 0 to 7 */

int adj[V][V];
int visited[V];

void addEdge(int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;          /* undirected graph */
}

/* DFS that prints every vertex of one component. */
void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);
    for (int i = 0; i < V; i++) {
        if (adj[v][i] == 1 && visited[i] == 0)
            dfs(i);
    }
}

int main(void) {
    /* Graph with THREE separate pieces:
     *   Component 1: 0-1-2     Component 2: 3-4     Component 3: 5-6-7
     */
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;
    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(3, 4);
    addEdge(5, 6);
    addEdge(6, 7);

    for (int i = 0; i < V; i++)
        visited[i] = 0;

    printf("=== Connected Components ===\n");
    printf("Graph: 0-1, 1-2, 3-4, 5-6, 6-7 (three separate pieces)\n\n");

    int components = 0;
    for (int i = 0; i < V; i++) {
        if (visited[i] == 0) {
            /* Unvisited vertex found: a new component starts here. */
            components++;
            printf("  Component %d: ", components);
            dfs(i);
            printf("\n");
        }
    }
    printf("\nTotal connected components: %d\n", components);
    printf("The graph is %s (more than one component).\n",
           (components == 1) ? "connected" : "NOT connected");
    return 0;
}
