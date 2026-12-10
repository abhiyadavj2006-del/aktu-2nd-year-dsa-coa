/*
 * 44_bfs.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: Breadth-First Search (BFS) - visit a graph level by level,
 *       like ripples spreading out from a stone dropped in water. All
 *       neighbours first, then neighbours of neighbours, and so on.
 * WHY IT MATTERS: The first graph traversal in Unit 5, a guaranteed
 *       exam question. BFS also finds the SHORTEST path (fewest edges)
 *       in an unweighted graph, and it is how social networks find
 *       "friends of friends".
 * HOW IT WORKS: Use a QUEUE. Put the start vertex in, mark it visited.
 *       While the queue is not empty: take the front vertex, print it,
 *       and push all its unvisited neighbours into the queue. The
 *       queue makes sure nearer vertices are visited before farther ones.
 *
 * Time complexity: O(V + E) with an adjacency list.
 * Space complexity: O(V) for the queue and the visited array.
 */
#include <stdio.h>

#define V 6                 /* vertices 0 to 5 */

int adj[V][V];              /* adjacency matrix of the graph */
int visited[V];             /* 1 = already visited */

/* --- A tiny queue (plain array + front/rear) for BFS --- */
int queue[100];
int front = 0, rear = 0;

void enqueue(int x) {
    queue[rear++] = x;
}

int dequeue(void) {
    return queue[front++];
}

int isQueueEmpty(void) {
    return front == rear;
}

void addEdge(int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;          /* undirected graph */
}

/* BFS from 'start': visit level by level. */
void bfs(int start) {
    for (int i = 0; i < V; i++)
        visited[i] = 0;     /* fresh start: nothing visited yet */
    front = rear = 0;

    visited[start] = 1;
    enqueue(start);

    printf("  BFS order: ");
    while (!isQueueEmpty()) {
        int current = dequeue();
        printf("%d ", current);
        /* Push every unvisited neighbour of 'current' into the queue. */
        for (int i = 0; i < V; i++) {
            if (adj[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("\n");
}

int main(void) {
    /* Graph:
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

    printf("=== Breadth-First Search (BFS) ===\n");
    printf("Graph: 0-1, 0-2, 1-3, 1-4, 2-4, 3-5, 4-5\n\n");
    printf("Starting from vertex 0:\n");
    bfs(0);
    printf("Starting from vertex 3:\n");
    bfs(3);
    printf("\nNotice: vertices are visited in increasing distance from\n");
    printf("the start - that is why BFS gives shortest paths.\n");
    return 0;
}
