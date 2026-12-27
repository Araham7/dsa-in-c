/* Example 01: Three ways to store a graph.
 *
 *     0 --- 1          undirected, 5 vertices, 5 edges
 *     |   / |
 *     |  /  |
 *     2     3 --- 4
 *
 * (a) ADJACENCY MATRIX  adj[u][v] = 1 if edge.   O(V^2) memory, O(1) "is there an edge?"
 * (b) ADJACENCY LIST    for each u, the list of neighbours.  O(V + E) memory, iterate
 *     neighbours in O(degree). Here: the array-based "forward star" from graph.h.
 * (c) EDGE LIST         just (u, v, w) triples. Perfect for Kruskal / Bellman-Ford.
 * Real life: a city map. Matrix = a big distance chart between every pair of
 * cities; list = each city's signboard listing only its direct roads.
 * Rule of thumb: sparse graph (E ~ V) -> list. Dense (E ~ V^2) or V <= ~1000 and
 * many edge lookups -> matrix.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/graph.h"

int main(void)
{
    int edges[][2] = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {3, 4}};
    int V = 5, E = 5;

    /* (a) matrix */
    int adj[5][5] = {{0}};
    for (int i = 0; i < E; i++) { adj[edges[i][0]][edges[i][1]] = 1; adj[edges[i][1]][edges[i][0]] = 1; }
    printf("matrix:\n");
    for (int u = 0; u < V; u++) { printf("  "); for (int v = 0; v < V; v++) printf("%d ", adj[u][v]); printf("\n"); }

    /* (b) list */
    Graph g;
    g_init(&g, V, 2 * E);
    for (int i = 0; i < E; i++) g_add2(&g, edges[i][0], edges[i][1], 1);
    printf("lists:\n");
    for (int u = 0; u < V; u++) {
        int deg = 0;
        printf("  %d:", u);
        for (int e = g.head[u]; e != -1; e = g.next[e]) { printf(" %d", g.to[e]); deg++; }
        printf("   (degree %d)\n", deg);
        int rowsum = 0;
        for (int v = 0; v < V; v++) rowsum += adj[u][v];
        assert(rowsum == deg);                         /* both views agree */
    }

    /* handshake lemma: sum of degrees = 2E */
    int sum = 0;
    for (int u = 0; u < V; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) sum++;
    assert(sum == 2 * E);
    printf("sum of degrees = %d = 2 * E\n", sum);

    /* (c) the edge list is just the 'edges' array itself */
    printf("memory for V = 100000, E = 200000:  matrix %.1f GB (as bytes),  list %.1f MB\n",
           1e5 * 1e5 / 1e9, (1e5 * 4 + 2 * 2e5 * (4 + 4 + 8)) / 1e6);
    g_free(&g);
    return 0;
}
