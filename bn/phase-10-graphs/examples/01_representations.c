/* উদাহরণ 01: Graph রাখার তিনটি উপায়।
 *
 *     0 --- 1          undirected, 5টি vertex, 5টি edge
 *     |   / |
 *     |  /  |
 *     2     3 --- 4
 *
 * (a) ADJACENCY MATRIX  edge থাকলে adj[u][v] = 1।   O(V^2) মেমরি, O(1) "edge আছে কি?"
 * (b) ADJACENCY LIST    প্রতিটি u-এর প্রতিবেশীর list।  O(V + E) মেমরি, প্রতিবেশীতে
 *     O(degree)-এ iterate। এখানে: graph.h-এর array-based "forward star"।
 * (c) EDGE LIST         শুধু (u, v, w) triple। Kruskal / Bellman-Ford-এর জন্য নিখুঁত।
 * বাস্তব জীবন: শহরের মানচিত্র। Matrix = প্রতিটি শহর-জোড়ার মধ্যে বড় দূরত্ব-তালিকা;
 * list = প্রতিটি শহরের signboard যা শুধু তার সরাসরি রাস্তা দেখায়।
 * মোটামুটি নিয়ম: sparse graph (E ~ V) -> list। Dense (E ~ V^2) বা V <= ~1000 আর
 * অনেক edge lookup -> matrix।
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
        assert(rowsum == deg);                         /* দুটি দৃষ্টিভঙ্গি মেলে */
    }

    /* handshake lemma: degree-র যোগফল = 2E */
    int sum = 0;
    for (int u = 0; u < V; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) sum++;
    assert(sum == 2 * E);
    printf("sum of degrees = %d = 2 * E\n", sum);

    /* (c) edge list হলো 'edges' অ্যারে নিজেই */
    printf("memory for V = 100000, E = 200000:  matrix %.1f GB (as bytes),  list %.1f MB\n",
           1e5 * 1e5 / 1e9, (1e5 * 4 + 2 * 2e5 * (4 + 4 + 8)) / 1e6);
    g_free(&g);
    return 0;
}
