/* Example 11: MINIMUM SPANNING TREE with KRUSKAL.
 *
 * Spanning tree: V-1 edges connecting all vertices, no cycles.
 * MST: the spanning tree with the smallest total weight.
 * Kruskal: sort edges by weight; take an edge if it joins two DIFFERENT
 * components (union-find says so), skip it if it would close a cycle.
 * O(E log E). Why greedy works: the CUT property - the lightest edge crossing
 * any cut is safe to take.
 * Real life: laying cable / water pipes / roads to connect all villages with the
 * least total length; clustering (stop before the last k-1 edges -> k clusters).
 * Checked against brute force over all edge subsets (small graphs).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int u, v, w; } Edge;
static int by_w(const void *a, const void *b) { return ((const Edge *)a)->w - ((const Edge *)b)->w; }
static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

/* returns total weight, or -1 if the graph is disconnected; used[] marks chosen edges */
long long kruskal(Edge *e, int m, int n, int *chosen_count)
{
    qsort(e, m, sizeof *e, by_w);
    int *p = malloc(n * sizeof(int)), taken = 0;
    for (int i = 0; i < n; i++) p[i] = i;
    long long total = 0;
    for (int i = 0; i < m && taken < n - 1; i++) {
        int a = find(p, e[i].u), b = find(p, e[i].v);
        if (a == b) continue;                          /* would make a cycle */
        p[a] = b;
        total += e[i].w;
        taken++;
    }
    free(p);
    *chosen_count = taken;
    return taken == n - 1 ? total : -1;
}

int main(void)
{
    /* villages demo */
    Edge v[] = {{0, 1, 4}, {0, 2, 3}, {1, 2, 1}, {1, 3, 2}, {2, 3, 4}, {3, 4, 2}, {4, 5, 6}, {3, 5, 7}};
    int c;
    long long t = kruskal(v, 8, 6, &c);
    printf("cheapest cable to connect 6 villages: %lld (using %d links)\n", t, c);
    assert(t == 14 && c == 5);                         /* 1 + 2 + 2 + 3 + 6 */

    Edge e[12];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 7), m = rnd(0, 11);
        for (int i = 0; i < m; i++) { e[i].u = rnd(0, n - 1); e[i].v = rnd(0, n - 1); e[i].w = rnd(1, 9); }
        long long best = -1;
        for (int mask = 0; mask < (1 << m); mask++) {  /* subsets of exactly n-1 edges that connect everything */
            if (__builtin_popcount(mask) != n - 1) continue;
            int p[7];
            for (int i = 0; i < n; i++) p[i] = i;
            int ok = 1; long long s = 0;
            for (int i = 0; i < m && ok; i++) if (mask >> i & 1) { int a = find(p, e[i].u), b = find(p, e[i].v); if (a == b) ok = 0; else { p[a] = b; s += e[i].w; } }
            if (ok && (best < 0 || s < best)) best = s;
        }
        if (n == 1) best = 0;
        Edge copy[12];
        for (int i = 0; i < m; i++) copy[i] = e[i];
        assert(kruskal(copy, m, n, &c) == best);
    }
    printf("Kruskal OK\n");
    return 0;
}
