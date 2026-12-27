/* Problem 22: Minimum EFFORT wala path. Heights grid; route ka effort us par
 *             do lagaataar cells ke beech SABSE BADA height antar hai.
 *             Top-left se bottom-right tak minimum effort dhoondho.
 * Teen tareeke (sab sahmat hone chahiye):
 *   (a) Dijkstra jahan "distance" = ab-tak-ka-max (phir bhi chalta hai: max monotone hai)
 *   (b) effort E par binary search + sirf diff <= E wale kadamon se BFS
 *   (c) union-find: badhte diff mein edges jodo jab tak start aur end jud na jaayein
 *       (yeh Kruskal hai - jawab MST path ka "bottleneck" hai)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "heap.h"
#include "dsu.h"
#include "rnd.h"

#define MAXC 30
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
static int H[MAXC][MAXC], R, C;
static int diff(int a, int b) { return abs(H[a / C][a % C] - H[b / C][b % C]); }

int effort_dijkstra(void)
{
    int n = R * C;
    long long best[MAXC * MAXC];
    for (int i = 0; i < n; i++) best[i] = INT32_MAX;
    Heap h = {0};
    best[0] = 0; heap_push(&h, 0);
    while (h.n) {
        long long key = heap_pop(&h), d = key >> 20;
        int u = (int)(key & 0xFFFFF);
        if (d > best[u]) continue;
        for (int k = 0; k < 4; k++) {
            int r = u / C + dr[k], c = u % C + dc[k];
            if (r < 0 || c < 0 || r >= R || c >= C) continue;
            int v = r * C + c;
            long long e = d > diff(u, v) ? d : diff(u, v);   /* max, sum nahi */
            if (e < best[v]) { best[v] = e; heap_push(&h, (e << 20) | v); }
        }
    }
    heap_free(&h);
    return (int)best[n - 1];
}

static int reachable(int limit)
{
    char seen[MAXC * MAXC] = {0};
    int q[MAXC * MAXC], h = 0, t = 0;
    seen[0] = 1; q[t++] = 0;
    while (h < t) {
        int u = q[h++];
        for (int k = 0; k < 4; k++) {
            int r = u / C + dr[k], c = u % C + dc[k];
            if (r < 0 || c < 0 || r >= R || c >= C) continue;
            int v = r * C + c;
            if (!seen[v] && diff(u, v) <= limit) { seen[v] = 1; q[t++] = v; }
        }
    }
    return seen[R * C - 1];
}
int effort_binary_search(void)
{
    int lo = 0, hi = 1000000;
    while (lo < hi) { int mid = (lo + hi) / 2; if (reachable(mid)) hi = mid; else lo = mid + 1; }
    return lo;
}

typedef struct { int w, a, b; } E;
static int cmpE(const void *x, const void *y) { return ((const E *)x)->w - ((const E *)y)->w; }
int effort_dsu(void)
{
    static E e[2 * MAXC * MAXC];
    int m = 0, n = R * C;
    for (int u = 0; u < n; u++) {
        if (u % C + 1 < C) e[m++] = (E){diff(u, u + 1), u, u + 1};
        if (u / C + 1 < R) e[m++] = (E){diff(u, u + C), u, u + C};
    }
    qsort(e, m, sizeof(E), cmpE);
    DSU d = dsu_new(n);
    int ans = 0;
    for (int i = 0; i < m && dsu_find(&d, 0) != dsu_find(&d, n - 1); i++) { dsu_unite(&d, e[i].a, e[i].b); ans = e[i].w; }
    dsu_free(&d);
    return ans;
}

int main(void)
{
    int demo[3][3] = {{1, 2, 2}, {3, 8, 2}, {5, 3, 5}};
    R = C = 3;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) H[i][j] = demo[i][j];
    assert(effort_dijkstra() == 2 && effort_binary_search() == 2 && effort_dsu() == 2);
    for (int it = 0; it < 300; it++) {
        R = rnd(1, 25); C = rnd(1, 25);
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) H[i][j] = rnd(1, 100);
        int a = effort_dijkstra();
        assert(a == effort_binary_search() && a == effort_dsu());
    }
    printf("p22 OK\n");
    return 0;
}
