/*
 * 43_graph_representations.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: The SAME graph stored in TWO ways: (1) an ADJACENCY MATRIX -
 *       a table where matrix[i][j] = 1 means "edge from i to j"; and
 *       (2) an ADJACENCY LIST - for each vertex, a linked list of its
 *       neighbours.
 * WHY IT MATTERS: The first topic of Unit 5. Every graph algorithm
 *       (BFS, DFS, Prim, Dijkstra...) starts from one of these two
 *       representations, and exams love asking "when is a matrix better
 *       than a list?" (Answer: matrix = O(1) edge check, O(V^2) space;
 *       list = O(V+E) space, best for sparse graphs.)
 * HOW IT WORKS: We build a small undirected graph with 5 vertices and
 *       6 edges, fill both structures from the same edge list, and
 *       print both so the learner can compare them side by side.
 *
 * Time complexity: Building either one: O(V + E). Edge check: matrix
 *       O(1), list O(degree of the vertex).
 */
#include <stdio.h>
#include <stdlib.h>

#define V 5                 /* number of vertices (0 to 4) */
#define E 6                 /* number of edges */

/* --- Adjacency list node: one neighbour in a vertex's list --- */
struct AdjNode {
    int vertex;
    struct AdjNode *next;
};

struct AdjNode *adjList[V]; /* one list head per vertex */

struct AdjNode *newAdjNode(int vertex) {
    struct AdjNode *node = (struct AdjNode *)malloc(sizeof(struct AdjNode));
    node->vertex = vertex;
    node->next = NULL;
    return node;
}

/* Add an undirected edge u-v to BOTH structures. */
void addEdge(int matrix[V][V], int u, int v) {
    matrix[u][v] = 1;
    matrix[v][u] = 1;               /* undirected: both directions */

    /* Prepend v to u's list, and u to v's list. */
    struct AdjNode *node = newAdjNode(v);
    node->next = adjList[u];
    adjList[u] = node;
    node = newAdjNode(u);
    node->next = adjList[v];
    adjList[v] = node;
}

void printMatrix(int matrix[V][V]) {
    printf("  Adjacency Matrix (row = from, column = to):\n");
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

void printList(void) {
    printf("  Adjacency List:\n");
    for (int i = 0; i < V; i++) {
        printf("   %d: ", i);
        struct AdjNode *p = adjList[i];
        while (p != NULL) {
            printf("%d -> ", p->vertex);
            p = p->next;
        }
        printf("NULL\n");
    }
}

int main(void) {
    /* Edges of the graph (undirected):
     *   0-1, 0-2, 1-2, 1-3, 2-4, 3-4
     */
    int edges[E][2] = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 4}, {3, 4}};

    int matrix[V][V] = {0};         /* all zeros to start */
    for (int i = 0; i < V; i++)
        adjList[i] = NULL;

    printf("=== Graph Representations ===\n");
    printf("Graph: 5 vertices (0-4), edges: 0-1, 0-2, 1-2, 1-3, 2-4, 3-4\n\n");
    for (int i = 0; i < E; i++)
        addEdge(matrix, edges[i][0], edges[i][1]);

    printMatrix(matrix);
    printf("\n");
    printList();

    printf("\nDegree of vertex 1 (count of 1s in row 1): ");
    int degree = 0;
    for (int j = 0; j < V; j++)
        degree += matrix[1][j];
    printf("%d (neighbours: 0, 2, 3)\n", degree);
    printf("Matrix space: O(V^2) = 25 cells. List space: O(V + E) = 11 nodes.\n");
    return 0;
}
