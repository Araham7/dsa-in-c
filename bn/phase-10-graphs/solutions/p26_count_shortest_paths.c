/* সমস্যা 26: Weighted undirected graph-এ (ধনাত্মক weight) 0 থেকে n-1 পর্যন্ত আলাদা
 *             shortest path-এর সংখ্যা (mod 1e9+7)।
 * Dijkstra + একটি counter ways[]:
 *   v-তে strictly ছোট পথ পাওয়া গেছে -> ways[v] = ways[u]
 *   সমান ছোট পথ পাওয়া গেছে        -> ways[v] += ways[u]
 * সঠিক কারণ u pop হয় তখনই যখন তার দূরত্ব আর গণনা চূড়ান্ত
 * (shortest path-এ তার সব predecessor strictly কাছে)।
 * এর সাথে যাচাই: Floyd-Warshall দূরত্ব অনুযায়ী sorted vertex-এ DP।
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
        g_random(&g, n, m, 0, 0, 1, 4);                /* ছোট weight: অনেক সমতা */
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) fw[i][j] = i == j ? 0 : INF;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) if (g.w[e] < fw[u][g.to[e]]) fw[u][g.to[e]] = g.w[e];
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (fw[i][k] < INF) for (int j = 0; j < n; j++) if (fw[k][j] < INF && fw[i][k] + fw[k][j] < fw[i][j]) fw[i][j] = fw[i][k] + fw[k][j];
        /* reference DP: vertex ঊর্ধ্বমুখী দূরত্বে process করো; ways[v] = shortest path-এ EDGE u->v-এর যোগফল */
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
