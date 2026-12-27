/* Example 09: BELLMAN-FORD - shortest paths when edges may be NEGATIVE,
 *             and detection of NEGATIVE CYCLES.
 *
 * A shortest path uses at most V-1 edges, so relaxing EVERY edge V-1 times is
 * enough. If a V-th round still improves something, a negative cycle is
 * reachable (you could go round it forever, getting cheaper each time).
 * O(V * E). Early exit when a round changes nothing.
 * Real life: currency ARBITRAGE - with weights -log(rate), a negative cycle is a
 * loop of exchanges that makes money. Also distance-vector routing (RIP).
 * Also shows WHY Dijkstra fails with a negative edge.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

/* returns 1 if a negative cycle is reachable from s; dist[] valid otherwise */
int bellman_ford(const Graph *g, int s, long long *dist)
{
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int round = 0; round < g->n; round++) {
        int changed = 0;
        for (int u = 0; u < g->n; u++) {
            if (dist[u] == INF) continue;              /* never relax from "unreachable" */
            for (int e = g->head[u]; e != -1; e = g->next[e])
                if (dist[u] + g->w[e] < dist[g->to[e]]) { dist[g->to[e]] = dist[u] + g->w[e]; changed = 1; }
        }
        if (!changed) return 0;                        /* settled early */
        if (round == g->n - 1) return 1;               /* still changing in round V: negative cycle */
    }
    return 0;
}

int main(void)
{
    /* Dijkstra trap:  0 -> 1 (2), 0 -> 2 (5), 2 -> 1 (-4)   true dist[1] = 1, but Dijkstra pops and FINALISES 1 at distance 2 first */
    Graph g;
    g_init(&g, 3, 3);
    g_add(&g, 0, 1, 2); g_add(&g, 0, 2, 5); g_add(&g, 2, 1, -4);
    long long d[3];
    assert(!bellman_ford(&g, 0, d) && d[1] == 1);
    printf("with a negative edge: dist[1] = %lld (Dijkstra, which finalises each vertex once, would say 2)\n", d[1]);
    g_add(&g, 1, 2, 1);                                /* 2 -> 1 -> 2 costs -3: negative cycle */
    assert(bellman_ford(&g, 0, d));
    printf("negative cycle detected\n");
    g_free(&g);

    for (int it = 0; it < 500; it++) {                 /* compare with "Floyd-Warshall says some reachable i has d[i][i] < 0" */
        int n = rnd(1, 15), m = rnd(0, 30);
        g_random(&g, n, m, 1, 0, -3, 10);
        long long fw[15][15];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) fw[i][j] = i == j ? 0 : INF;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) if (g.w[e] < fw[u][g.to[e]]) fw[u][g.to[e]] = g.w[e];
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (fw[i][k] < INF && fw[k][j] < INF && fw[i][k] + fw[k][j] < fw[i][j]) fw[i][j] = fw[i][k] + fw[k][j];
        int s = rnd(0, n - 1), want = 0;
        for (int v = 0; v < n; v++) if (fw[s][v] < INF && fw[v][v] < 0) want = 1;
        long long *dist = malloc(n * sizeof(long long));
        int got = bellman_ford(&g, s, dist);
        assert(got == want);
        if (!got) for (int v = 0; v < n; v++) assert(dist[v] == fw[s][v]);
        free(dist); g_free(&g);
    }
    printf("Bellman-Ford OK\n");
    return 0;
}
