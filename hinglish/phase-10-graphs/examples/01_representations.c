/* Example 01: Graph rakhne ke teen tareeke.
 *
 *     0 --- 1          undirected, 5 vertices, 5 edges
 *     |   / |
 *     |  /  |
 *     2     3 --- 4
 *
 * (a) ADJACENCY MATRIX  edge ho to adj[u][v] = 1.   O(V^2) memory, O(1) "kya edge hai?"
 * (b) ADJACENCY LIST    har u ke liye, padosiyon ki list.  O(V + E) memory, padosiyon par
 *     O(degree) mein iterate. Yahan: graph.h ka array-based "forward star".
 * (c) EDGE LIST         bas (u, v, w) triples. Kruskal / Bellman-Ford ke liye perfect.
 * Asli zindagi: shehar ka naksha. Matrix = har jodi shehron ke beech bada distance chart;
 * list = har shehar ka signboard jo sirf uski seedhi sadkein dikhata hai.
 * Thumb rule: sparse graph (E ~ V) -> list. Dense (E ~ V^2) ya V <= ~1000 aur
 * bahut edge lookups -> matrix.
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
        assert(rowsum == deg);                         /* dono views sahmat hain */
    }

    /* handshake lemma: degrees ka jod = 2E */
    int sum = 0;
    for (int u = 0; u < V; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) sum++;
    assert(sum == 2 * E);
    printf("sum of degrees = %d = 2 * E\n", sum);

    /* (c) edge list bas 'edges' array khud hai */
    printf("memory for V = 100000, E = 200000:  matrix %.1f GB (as bytes),  list %.1f MB\n",
           1e5 * 1e5 / 1e9, (1e5 * 4 + 2 * 2e5 * (4 + 4 + 8)) / 1e6);
    g_free(&g);
    return 0;
}
