/* Problem 37: Minimum height trees. Given a TREE (n nodes, n-1 edges), which
 *             root(s) give the smallest height? (There are always 1 or 2: the
 *             CENTRE(s) of the longest path.)
 * Peel the tree like an ONION: remove all current leaves, then the new leaves,
 * ... until 1 or 2 nodes remain. That is Kahn's algorithm on degrees (leaf =
 * degree 1). O(n).
 * Checked against: compute the height from every root with BFS, take the minimum.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

int centres(int n, int (*e)[2], int *out)
{
    if (n == 1) { out[0] = 0; return 1; }
    Graph g; g_init(&g, n, 2 * (n - 1));
    int *deg = calloc(n, sizeof(int)), *q = malloc(n * sizeof(int)), h = 0, t = 0, left = n;
    for (int i = 0; i < n - 1; i++) { g_add2(&g, e[i][0], e[i][1], 1); deg[e[i][0]]++; deg[e[i][1]]++; }
    for (int u = 0; u < n; u++) if (deg[u] == 1) q[t++] = u;
    while (left > 2) {
        int layer_end = t;
        left -= layer_end - h;                         /* remove the whole current layer of leaves */
        for (; h < layer_end; h++) {
            int u = q[h];
            for (int x = g.head[u]; x != -1; x = g.next[x]) if (--deg[g.to[x]] == 1) q[t++] = g.to[x];
        }
    }
    int k = 0;
    for (int i = h; i < t; i++) out[k++] = q[i];
    if (k > 1 && out[0] > out[1]) { int x = out[0]; out[0] = out[1]; out[1] = x; }
    free(deg); free(q); g_free(&g);
    return k;
}

int main(void)
{
    int e1[][2] = {{1, 0}, {1, 2}, {1, 3}}, e2[][2] = {{3, 0}, {3, 1}, {3, 2}, {3, 4}, {5, 4}}, out[2];
    assert(centres(4, e1, out) == 1 && out[0] == 1);
    assert(centres(6, e2, out) == 2 && out[0] == 3 && out[1] == 4);
    int e[200][2];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 120);
        for (int v = 1; v < n; v++) { e[v - 1][0] = rnd(0, v - 1); e[v - 1][1] = v; }
        Graph g; g_init(&g, n, 2 * n);
        for (int i = 0; i < n - 1; i++) g_add2(&g, e[i][0], e[i][1], 1);
        int h[120], best = 1 << 30, want[2], kw = 0;
        for (int r = 0; r < n; r++) {
            int d[120], q[120], hd = 0, tl = 0;
            for (int i = 0; i < n; i++) d[i] = -1;
            d[r] = 0; q[tl++] = r; h[r] = 0;
            while (hd < tl) { int u = q[hd++]; if (d[u] > h[r]) h[r] = d[u]; for (int x = g.head[u]; x != -1; x = g.next[x]) if (d[g.to[x]] < 0) { d[g.to[x]] = d[u] + 1; q[tl++] = g.to[x]; } }
            if (h[r] < best) best = h[r];
        }
        for (int r = 0; r < n; r++) if (h[r] == best) want[kw++] = r;
        int k = centres(n, e, out);
        assert(k == kw);
        for (int i = 0; i < k; i++) assert(out[i] == want[i]);
        g_free(&g);
    }
    printf("p37 OK\n");
    return 0;
}
