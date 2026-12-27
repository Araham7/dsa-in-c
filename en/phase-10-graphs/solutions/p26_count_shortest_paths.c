/* Problem 26: Number of DIFFERENT shortest paths from 0 to n-1 (mod 1e9+7) in a
 *             weighted undirected graph (positive weights).
 * Dijkstra + a counter ways[]:
 *   found a strictly shorter route to v -> ways[v] = ways[u]
 *   found an EQUALLY short route        -> ways[v] += ways[u]
 * Correct because u is popped only after its distance AND its count are final
 * (all its predecessors on shortest paths are strictly closer).
 * Checked against: DP over vertices sorted by Floyd-Warshall distance.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"
#include "heap.h"

#define MOD 1000000007LL

long long count_paths(const Graph *g)
{
    int n = g->n;
    long long *dist = malloc(n * sizeof(long long)), *ways = calloc(n, sizeof(long long));
    for (int i = 0; i < n; i++) dist[i] = INF;
    Heap h = {0};
    dist[0] = 0; ways[0] = 1; heap_push(&h, 0);
    while (h.n) {
        long long key = heap_pop(&h), d = key >> 20; int u = (int)(key & 0xFFFFF);
        if (d > dist[u]) continue;
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            long long nd = d + g->w[e];
            if (nd < dist[v]) { dist[v] = nd; ways[v] = ways[u]; heap_push(&h, (nd << 20) | v); }
            else if (nd == dist[v]) ways[v] = (ways[v] + ways[u]) % MOD;
        }
    }
    long long r = ways[n - 1];
    heap_free(&h); free(dist); free(ways);
    return r;
}

int main(void)
{
    static long long fw[40][40];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 40), m = rnd(0, 150);
        Graph g;
        g_random(&g, n, m, 0, 0, 1, 4);                /* small weights: many ties */
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) fw[i][j] = i == j ? 0 : INF;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) if (g.w[e] < fw[u][g.to[e]]) fw[u][g.to[e]] = g.w[e];
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (fw[i][k] < INF) for (int j = 0; j < n; j++) if (fw[k][j] < INF && fw[i][k] + fw[k][j] < fw[i][j]) fw[i][j] = fw[i][k] + fw[k][j];
        /* reference DP: process vertices in increasing distance; ways[v] = sum over EDGES u->v on a shortest path */
        int order[40];
        for (int i = 0; i < n; i++) order[i] = i;
        for (int i = 1; i < n; i++) for (int j = i; j > 0 && fw[0][order[j]] < fw[0][order[j - 1]]; j--) { int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t; }
        long long ways[40] = {0};
        ways[0] = 1;
        for (int i = 0; i < n; i++) {
            int v = order[i];
            if (v == 0 || fw[0][v] == INF) continue;
            for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e])
                if (g.to[e] == v && fw[0][u] < INF && fw[0][u] + g.w[e] == fw[0][v]) ways[v] = (ways[v] + ways[u]) % MOD;
        }
        assert(count_paths(&g) == ways[n - 1]);
        g_free(&g);
    }
    printf("p26 OK\n");
    return 0;
}
