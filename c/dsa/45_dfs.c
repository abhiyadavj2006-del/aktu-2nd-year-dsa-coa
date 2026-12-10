/*
 * 45_dfs.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: Depth-First Search (DFS) - explore a graph by going as DEEP as
 *       possible down one path before backtracking, like walking a maze
 *       and always taking the first unexplored turn.
 * WHY IT MATTERS: The second graph traversal in Unit 5 and a standard
 *       exam question. DFS is the base of many algorithms: connected
 *       components (file 46), cycle detection, topological sort.
 * HOW IT WORKS: Recursion does the work. Visit a vertex, mark it, then
 *       DFS each unvisited neighbour. When a path runs out, the
 *       recursion backtracks to the last vertex that still has an
 *       unexplored neighbour. (BFS used a queue; DFS uses the call
 *       stack - that is the only real difference.)
 *
 * Time complexity: O(V + E) with an adjacency list.
 * Space complexity: O(V) for the recursion stack and the visited array.
 */
#include <stdio.h>

#define V 6                 /* vertices 0 to 5 */

int adj[V][V];
int visited[V];

void addEdge(int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;          /* undirected graph */
}

/* DFS from vertex 'v': print it, then go deep into each neighbour. */
void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);
    for (int i = 0; i < V; i++) {
        if (adj[v][i] == 1 && visited[i] == 0)
            dfs(i);         /* go deep before trying the next neighbour */
    }
}

int main(void) {
    /* Same graph as file 44 (BFS), so the two orders can be compared:
     *   0 -- 1 -- 3
     *   |    |    |
     *   2 -- 4 -- 5
     */
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 4);
    addEdge(3, 5);
    addEdge(4, 5);

    printf("=== Depth-First Search (DFS, recursive) ===\n");
    printf("Graph: 0-1, 0-2, 1-3, 1-4, 2-4, 3-5, 4-5\n\n");

    for (int i = 0; i < V; i++)
        visited[i] = 0;
    printf("DFS from vertex 0: ");
    dfs(0);
    printf("\n");

    for (int i = 0; i < V; i++)
        visited[i] = 0;
    printf("DFS from vertex 3: ");
    dfs(3);
    printf("\n\nCompare with BFS (file 44) on the same graph: BFS visits\n");
    printf("level by level, DFS dives deep down one path first.\n");
    return 0;
}
