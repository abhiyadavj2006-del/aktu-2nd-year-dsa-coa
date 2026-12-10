/*
 * 48_kruskals_mst.c  (AKTU KCS-301 / BCS-301, Unit 5 - Graphs)
 * --------------------------------------------------------------------------
 * WHAT: Kruskal's algorithm also finds a MINIMUM SPANNING TREE, but it
 *       works the opposite way from Prim's (file 47): instead of growing
 *       one tree, it sorts ALL edges by weight and picks the cheapest
 *       ones, skipping any edge that would form a cycle.
 * WHY IT MATTERS: The second MST algorithm of Unit 5 - exams often ask
 *       to compare Prim's and Kruskal's. Kruskal's is simpler to trace
 *       by hand and is the classic use of the UNION-FIND data structure.
 * HOW IT WORKS: (1) Sort all edges by weight (smallest first).
 *       (2) Take them one by one. UNION-FIND tracks which vertices are
 *       already connected: if the edge's two ends are in DIFFERENT sets,
 *       take the edge and union the sets; if they are in the SAME set,
 *       the edge would make a cycle - skip it. Stop after V-1 edges.
 *
 * Time complexity: O(E log E) - sorting the edges dominates.
 */
#include <stdio.h>
#include <stdlib.h>

#define V 5                 /* vertices 0 to 4 */
#define E 7                 /* number of edges */

/* One edge: its two ends and its weight. */
struct Edge {
    int src, dest, weight;
};

/* --- Union-Find: tracks which vertices are already connected. --- */
int parent[V];

/* Find the set (root) a vertex belongs to. */
int find(int x) {
    if (parent[x] == x)
        return x;
    return find(parent[x]);
}

/* Union two sets: attach the root of one under the root of the other. */
void unionSets(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);
    parent[rootX] = rootY;
}

/* Sort edges by weight (simple bubble sort - the edge list is small). */
int compareEdges(const void *a, const void *b) {
    return ((struct Edge *)a)->weight - ((struct Edge *)b)->weight;
}

int main(void) {
    /* Same weighted graph as Prim's (file 47) so the MST can be compared:
     *   0-1: 2, 0-3: 6, 1-2: 3, 1-3: 8, 1-4: 5, 2-4: 7, 3-4: 9
     */
    struct Edge edges[E] = {
        {0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8},
        {1, 4, 5}, {2, 4, 7}, {3, 4, 9}
    };

    printf("=== Kruskal's Minimum Spanning Tree ===\n");
    printf("Step 1: sort all edges by weight (smallest first).\n\n");

    qsort(edges, E, sizeof(struct Edge), compareEdges);
    for (int i = 0; i < E; i++)
        printf("  Edge %d-%d : weight %d\n", edges[i].src, edges[i].dest, edges[i].weight);

    /* Step 2: every vertex starts in its own set. */
    for (int i = 0; i < V; i++)
        parent[i] = i;

    printf("\nStep 2: take edges in order, skip any that forms a cycle.\n");
    int taken = 0;              /* edges accepted into the MST */
    int total = 0;
    for (int i = 0; i < E && taken < V - 1; i++) {
        int u = edges[i].src, v = edges[i].dest;
        if (find(u) != find(v)) {
            /* Different sets: safe to take, no cycle. */
            printf("  Take   %d-%d (weight %d)\n", u, v, edges[i].weight);
            unionSets(u, v);
            total += edges[i].weight;
            taken++;
        } else {
            printf("  Skip   %d-%d (weight %d) - would form a cycle\n",
                   u, v, edges[i].weight);
        }
    }
    printf("\nTotal cost of MST: %d\n", total);
    printf("(Same total as Prim's on this graph - both find the minimum.)\n");
    return 0;
}
