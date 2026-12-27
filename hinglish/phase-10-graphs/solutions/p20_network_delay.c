/* Problem 20: Network delay time. Signal node k se shuru hota hai aur
 *             directed, timed links par chalta hai. SAARE nodes tak pahunchne mein kitna samay? (-1 agar koi
 *             node tak kabhi na pahunche.)  = v par dist(k, v) ka max, DIJKSTRA se.
 * Saath mein: kaunse node tak sabse AAKHIR mein pahunchta hai, aur uska poora route.
 * Floyd-Warshall se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"
#include "heap.h"

long long network_delay(const Graph *g, int k, int *last, int *route, int *route_len)
{
    int n = g->n, *par = malloc(n * sizeof(int));
    long long *dist = malloc(n * sizeof(long long)), worst = 0;
    for (int i = 0; i < n; i++) { dist[i] = INF; par[i] = -1; }
    Heap h = {0};
    dist[k] = 0; heap_push(&h, k);
    while (h.n) {
        long long key = heap_pop(&h), d = key >> 20;
        int u = (int)(key & 0xFFFFF);
        if (d > dist[u]) continue;
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            if (d + g->w[e] < dist[v]) { dist[v] = d + g->w[e]; par[v] = u; heap_push(&h, (dist[v] << 20) | v); }
        }
    }
    *last = k;
    for (int v = 0; v < n; v++) {
        if (dist[v] == INF) { worst = -1; break; }
        if (dist[v] > worst) { worst = dist[v]; *last = v; }
    }
    *route_len = 0;
    if (worst >= 0) {
        for (int v = *last; v != -1; v = par[v]) route[(*route_len)++] = v;
        for (int i = 0; i < *route_len / 2; i++) { int t = route[i]; route[i] = route[*route_len - 1 - i]; route[*route_len - 1 - i] = t; }
    }
    heap_free(&h); free(dist); free(par);
    return worst;
}

int main(void)
{
    Graph g;
    g_init(&g, 4, 3);
    g_add(&g, 1, 0, 1); g_add(&g, 1, 2, 1); g_add(&g, 2, 3, 1);   /* LeetCode udaharan, 0-indexed */
    int last, route[64], rl;
    assert(network_delay(&g, 1, &last, route, &rl) == 2 && last == 3 && rl == 3);
    g_free(&g);
    static long long fw[60][60];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 60), m = rnd(0, 400);
        g_random(&g, n, m, 1, 0, 0, 100);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) fw[i][j] = i == j ? 0 : INF;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) if (g.w[e] < fw[u][g.to[e]]) fw[u][g.to[e]] = g.w[e];
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (fw[i][k] < INF) for (int j = 0; j < n; j++) if (fw[k][j] < INF && fw[i][k] + fw[k][j] < fw[i][j]) fw[i][j] = fw[i][k] + fw[k][j];
        int k = rnd(0, n - 1);
        long long want = 0;
        for (int v = 0; v < n; v++) { if (fw[k][v] == INF) { want = -1; break; } if (fw[k][v] > want) want = fw[k][v]; }
        long long got = network_delay(&g, k, &last, route, &rl);
        assert(got == want);
        if (got >= 0) assert(fw[k][last] == got && route[0] == k && route[rl - 1] == last);
        g_free(&g);
    }
    printf("p20 OK\n");
    return 0;
}
