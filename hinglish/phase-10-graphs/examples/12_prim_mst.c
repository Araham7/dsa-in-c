/* Example 12: PRIM ke saath MINIMUM SPANNING TREE.
 *
 * Start vertex se EK tree badhao: baar-baar tree se nikalne wali sabse sasti edge
 * jodo (candidate edges ka heap). Dijkstra jaisa, par key start se doori nahi,
 * EDGE weight hai.
 *   - heap version:  O(E log V)  - sparse graphs
 *   - array version: O(V^2)      - dense graphs / complete graphs (jaise plane mein points)
 * Dono ko Kruskal jitna hi kul weight dena chahiye (MST weight unique hai tab bhi
 * jab tree khud unique nahi).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"
#include "../solutions/heap.h"

long long prim_heap(const Graph *g)                    /* disconnected ho to -1 */
{
    char *in = calloc(g->n, 1);
    Heap h = {0};
    long long total = 0;
    int count = 0;
    heap_push(&h, 0);                                  /* key = weight * 2^20 + vertex; vertex 0 se weight 0 ke saath shuru */
    while (h.n) {
        long long key = heap_pop(&h);
        int u = (int)(key & ((1 << 20) - 1));
        if (in[u]) continue;                           /* pehle se tree mein: purana candidate */
        in[u] = 1;
        total += key >> 20;
        count++;
        for (int e = g->head[u]; e != -1; e = g->next[e]) if (!in[g->to[e]]) heap_push(&h, (g->w[e] << 20) | g->to[e]);
    }
    free(in); heap_free(&h);
    return count == g->n ? total : -1;
}

long long prim_dense(int n, long long (*w)[64])       /* w[i][j] = weight ya INF */
{
    long long best[64], total = 0;
    char in[64] = {0};
    for (int i = 0; i < n; i++) best[i] = INF;
    best[0] = 0;
    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++) if (!in[i] && (u < 0 || best[i] < best[u])) u = i;
        if (best[u] == INF) return -1;
        in[u] = 1;
        total += best[u];
        for (int v = 0; v < n; v++) if (!in[v] && w[u][v] < best[v]) best[v] = w[u][v];
    }
    return total;
}

typedef struct { int u, v, w; } Edge;
static int by_w(const void *a, const void *b) { return ((const Edge *)a)->w - ((const Edge *)b)->w; }
static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

int main(void)
{
    static long long W[64][64];
    static Edge E[2000];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 64), m = rnd(0, 600);
        Graph g;
        g_init(&g, n, 2 * m);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) W[i][j] = INF;
        for (int k = 0; k < m; k++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(1, 100);
            g_add2(&g, u, v, w);
            E[k] = (Edge){u, v, w};
            if (w < W[u][v]) W[u][v] = W[v][u] = w;
        }
        qsort(E, m, sizeof(Edge), by_w);               /* reference ki tarah Kruskal */
        int p[64], taken = 0;
        long long kr = 0;
        for (int i = 0; i < n; i++) p[i] = i;
        for (int i = 0; i < m; i++) { int a = find(p, E[i].u), b = find(p, E[i].v); if (a != b) { p[a] = b; kr += E[i].w; taken++; } }
        if (taken != n - 1) kr = -1;
        assert(prim_heap(&g) == kr && prim_dense(n, W) == kr);
        g_free(&g);
    }
    printf("Prim (heap and dense) OK\n");
    return 0;
}
