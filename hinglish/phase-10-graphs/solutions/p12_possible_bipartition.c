/* Problem 12: n log, "naapasand" jodiyon ki list. Kya unhe do
 *             groups mein aise baanta ja sakta hai ki ek doosre ko naapasand karne wali koi jodi ek group mein na ho?
 *   = kya dislike graph BIPARTITE hai?
 * DSU se bhi hal: har insaan u ke liye, u ke saare dushman EK group mein hone chahiye
 * (doosre wale mein). Isliye u ke saare dushmanon ko saath unite karo; agar u apne kisi
 * dushman ke same set mein aa jaaye, to asambhav hai.
 * Saare 2^n splits par brute force ke khilaaf dono versions.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

int bipartition_bfs(int n, int (*d)[2], int m)
{
    Graph g; g_init(&g, n, 2 * m);
    for (int i = 0; i < m; i++) g_add2(&g, d[i][0], d[i][1], 1);
    int *col = malloc(n * sizeof(int)), *q = malloc(n * sizeof(int)), ok = 1;
    for (int i = 0; i < n; i++) col[i] = -1;
    for (int s = 0; s < n && ok; s++) {
        if (col[s] >= 0) continue;
        int h = 0, t = 0;
        col[s] = 0; q[t++] = s;
        while (h < t && ok) {
            int u = q[h++];
            for (int e = g.head[u]; e != -1; e = g.next[e]) {
                int v = g.to[e];
                if (col[v] < 0) { col[v] = !col[u]; q[t++] = v; }
                else if (col[v] == col[u]) { ok = 0; break; }
            }
        }
    }
    free(col); free(q); g_free(&g);
    return ok;
}

static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
int bipartition_dsu(int n, int (*d)[2], int m)
{
    Graph g; g_init(&g, n, 2 * m);
    for (int i = 0; i < m; i++) g_add2(&g, d[i][0], d[i][1], 1);
    int *p = malloc(n * sizeof(int)), ok = 1;
    for (int i = 0; i < n; i++) p[i] = i;
    for (int u = 0; u < n && ok; u++) {
        int first = -1;
        for (int e = g.head[u]; e != -1; e = g.next[e]) {
            int v = g.to[e];
            if (find(p, u) == find(p, v)) { ok = 0; break; }
            if (first < 0) first = v; else p[find(p, v)] = find(p, first);   /* u ke saare dushman saath */
        }
    }
    free(p); g_free(&g);
    return ok;
}

int main(void)
{
    int a[][2] = {{0, 1}, {0, 2}, {1, 3}}, b[][2] = {{0, 1}, {1, 2}, {0, 2}};
    assert(bipartition_bfs(4, a, 3) && !bipartition_bfs(3, b, 3) && bipartition_dsu(4, a, 3) && !bipartition_dsu(3, b, 3));
    int d[20][2];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 10), m = rnd(0, 14);
        for (int i = 0; i < m; i++) { d[i][0] = rnd(0, n - 1); d[i][1] = rnd(0, n - 1); }
        int want = 0;
        for (int mask = 0; mask < (1 << n) && !want; mask++) {
            int ok = 1;
            for (int i = 0; i < m; i++) if ((mask >> d[i][0] & 1) == (mask >> d[i][1] & 1)) ok = 0;
            want = ok;
        }
        assert(bipartition_bfs(n, d, m) == want && bipartition_dsu(n, d, m) == want);
    }
    printf("p12 OK\n");
    return 0;
}
