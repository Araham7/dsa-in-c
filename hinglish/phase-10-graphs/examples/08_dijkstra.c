/* Example 08: DIJKSTRA - NON-NEGATIVE edge weights ke saath shortest paths.
 *
 * BFS jaisa, par frontier doori se ordered PRIORITY QUEUE hai:
 *   dist[s] = 0; push (0, s)
 *   dohraao: sabse paas wala (d, u) pop karo; agar d > dist[u] to chhodo (purani entry)
 *           har edge u -> v (w) ke liye: agar dist[u] + w < dist[v], update aur push.
 * Jab vertex apni asli doori ke saath pop hota hai to woh final hai - baad mein kuch bhi
 * chhota nahi ho sakta, kyunki saare weights >= 0 hain. (Ek negative edge ise tod deta hai!)
 * Binary heap ke saath O((V + E) log V) (purani entries ka "lazy deletion").
 * Asli zindagi: Google Maps / SatNav route; network routing (OSPF).
 * Bellman-Ford, aur dense graphs ke liye O(V^2) array version se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"
#include "../solutions/heap.h"

/* heap key = dist * 2^20 + vertex  (vertex < 2^20, dist < 2^40) */
void dijkstra(const Graph *g, int s, long long *dist, int *parent)
{
    for (int i = 0; i < g->n; i++) { dist[i] = INF; parent[i] = -1; }
    Heap h = {0};
    dist[s] = 0;
    heap_push(&h, s);
    while (h.n) {
        long long key = heap_pop(&h), d = key >> 20;
        int u = (int)(key & ((1 << 20) - 1));
        if (d > dist[u]) continue;                     /* ek purani, bekaar entry */
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            if (dist[u] + g->w[e] < dist[v]) {
                dist[v] = dist[u] + g->w[e];
                parent[v] = u;
                heap_push(&h, (dist[v] << 20) | v);
            }
        }
    }
    heap_free(&h);
}

void dijkstra_dense(const Graph *g, int s, long long *dist)   /* O(V^2), koi heap nahi: E ~ V^2 hone par best */
{
    char *done = calloc(g->n, 1);
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int it = 0; it < g->n; it++) {
        int u = -1;
        for (int i = 0; i < g->n; i++) if (!done[i] && (u < 0 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;
        done[u] = 1;
        for (int e = g->head[u]; e != -1; e = g->next[e]) if (dist[u] + g->w[e] < dist[g->to[e]]) dist[g->to[e]] = dist[u] + g->w[e];
    }
    free(done);
}

int main(void)
{
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 80), m = rnd(0, 400);
        Graph g;
        g_random(&g, n, m, rnd(0, 1), 0, 0, 100);
        long long *d = malloc(n * sizeof(long long)), *d2 = malloc(n * sizeof(long long)), *bf = malloc(n * sizeof(long long));
        int *par = malloc(n * sizeof(int)), s = rnd(0, n - 1);
        dijkstra(&g, s, d, par);
        dijkstra_dense(&g, s, d2);
        for (int i = 0; i < n; i++) bf[i] = INF;
        bf[s] = 0;
        for (int r = 0; r < n; r++) for (int u = 0; u < n; u++) if (bf[u] < INF)
            for (int e = g.head[u]; e != -1; e = g.next[e]) if (bf[u] + g.w[e] < bf[g.to[e]]) bf[g.to[e]] = bf[u] + g.w[e];
        for (int i = 0; i < n; i++) {
            assert(d[i] == bf[i] && d2[i] == bf[i]);
            if (i != s && d[i] < INF) {                /* parent edge sach mein doori samjhaati hai */
                int ok = 0;
                for (int e = g.head[par[i]]; e != -1; e = g.next[e]) if (g.to[e] == i && d[par[i]] + g.w[e] == d[i]) ok = 1;
                assert(ok);
            }
        }
        free(d); free(d2); free(bf); free(par); g_free(&g);
    }
    printf("Dijkstra OK\n");
    return 0;
}
