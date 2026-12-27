/* Problem 30: MINIMAX path queries: jodi (s, t) ke liye, s se t tak ke saare paths par,
 *             path par SABSE BHAARI edge ko minimise karo. (Ek truck jise sabse
 *             khadi chadhaai se bachna hai; sabse kam bandwidth wala link bottleneck hai.)
 * Tathya: minimax path hamesha MINIMUM SPANNING TREE mein hota hai.
 * Jawab dene ke do tareeke:
 *   (a) MST banao (Kruskal), phir s se t tak tree path par chalo (MST mein BFS
 *       jo ab tak ki sabse bhaari edge record kare)
 *   (b) Kruskal dohraao: jawab us edge ka weight hai jis par s aur t
 *       pehli baar same DSU set mein aate hain.
 * Modified Floyd-Warshall se jaancha: d[i][j] = k par max(d[i][k], d[k][j]) ka min.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "dsu.h"
#include "graph.h"

typedef struct { int u, v, w; } E;
static int cmpE(const void *a, const void *b) { return ((const E *)a)->w - ((const E *)b)->w; }

/* MST + BFS se jawab */
long long minimax_mst(const Graph *mst, int s, int t)
{
    int n = mst->n, *q = malloc(n * sizeof(int)), h = 0, tl = 0;
    long long *mx = malloc(n * sizeof(long long)), r;
    for (int i = 0; i < n; i++) mx[i] = -1;
    mx[s] = 0; q[tl++] = s;
    while (h < tl) {
        int u = q[h++];
        for (int e = mst->head[u]; e != -1; e = mst->next[e]) {
            int v = mst->to[e];
            if (mx[v] >= 0) continue;
            mx[v] = mx[u] > mst->w[e] ? mx[u] : mst->w[e];
            q[tl++] = v;
        }
    }
    r = mx[t];
    free(q); free(mx);
    return r;                                          /* connected nahi to -1 */
}

/* Kruskal kram se jawab: woh edge weight jo pehli baar s aur t ko jodti hai */
long long minimax_kruskal(int n, E *e, int m, int s, int t)
{
    if (s == t) return 0;
    DSU d = dsu_new(n);
    long long ans = -1;
    for (int i = 0; i < m && ans < 0; i++) {
        dsu_unite(&d, e[i].u, e[i].v);
        if (dsu_find(&d, s) == dsu_find(&d, t)) ans = e[i].w;
    }
    dsu_free(&d);
    return ans;
}

int main(void)
{
    static long long fw[40][40];
    E e[200];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 40), m = rnd(0, 120);
        for (int i = 0; i < m; i++) { e[i].u = rnd(0, n - 1); e[i].v = rnd(0, n - 1); e[i].w = rnd(1, 100); }
        qsort(e, m, sizeof(E), cmpE);
        Graph mst;
        g_init(&mst, n, 2 * n);
        DSU d = dsu_new(n);
        for (int i = 0; i < m; i++) if (dsu_unite(&d, e[i].u, e[i].v)) g_add2(&mst, e[i].u, e[i].v, e[i].w);
        dsu_free(&d);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) fw[i][j] = i == j ? 0 : INF;
        for (int i = 0; i < m; i++) if (e[i].w < fw[e[i].u][e[i].v]) fw[e[i].u][e[i].v] = fw[e[i].v][e[i].u] = e[i].w;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            long long through = fw[i][k] > fw[k][j] ? fw[i][k] : fw[k][j];
            if (through < fw[i][j]) fw[i][j] = through;
        }
        for (int q = 0; q < 40; q++) {
            int s = rnd(0, n - 1), t = rnd(0, n - 1);
            long long want = fw[s][t] == INF ? -1 : fw[s][t];
            assert(minimax_mst(&mst, s, t) == want && minimax_kruskal(n, e, m, s, t) == want);
        }
        g_free(&mst);
    }
    printf("p30 OK\n");
    return 0;
}
