/* उदाहरण 01: Graph रखने के तीन तरीके।
 *
 *     0 --- 1          undirected, 5 vertices, 5 edges
 *     |   / |
 *     |  /  |
 *     2     3 --- 4
 *
 * (a) ADJACENCY MATRIX  edge हो तो adj[u][v] = 1।   O(V^2) मेमोरी, O(1) "क्या edge है?"
 * (b) ADJACENCY LIST    हर u के लिए, पड़ोसियों की list।  O(V + E) मेमोरी, पड़ोसियों पर
 *     O(degree) में iterate। यहाँ: graph.h का array-based "forward star"।
 * (c) EDGE LIST         बस (u, v, w) triples। Kruskal / Bellman-Ford के लिए perfect।
 * असल ज़िंदगी: शहर का नक्शा। Matrix = हर जोड़ी शहरों के बीच बड़ा distance chart;
 * list = हर शहर का signboard जो सिर्फ़ उसकी सीधी सड़कें दिखाता है।
 * Thumb rule: sparse graph (E ~ V) -> list। Dense (E ~ V^2) या V <= ~1000 और
 * बहुत edge lookups -> matrix।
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
        assert(rowsum == deg);                         /* दोनों views सहमत हैं */
    }

    /* handshake lemma: degrees का योग = 2E */
    int sum = 0;
    for (int u = 0; u < V; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) sum++;
    assert(sum == 2 * E);
    printf("sum of degrees = %d = 2 * E\n", sum);

    /* (c) edge list बस 'edges' ऐरे ख़ुद है */
    printf("memory for V = 100000, E = 200000:  matrix %.1f GB (as bytes),  list %.1f MB\n",
           1e5 * 1e5 / 1e9, (1e5 * 4 + 2 * 2e5 * (4 + 4 + 8)) / 1e6);
    g_free(&g);
    return 0;
}
