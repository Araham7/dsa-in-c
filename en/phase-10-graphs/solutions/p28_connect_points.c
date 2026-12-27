/* Problem 28: Minimum cost to connect all points, cost = MANHATTAN distance
 *             |x1-x2| + |y1-y2|.
 * The graph is COMPLETE (every pair is an edge): E = n^2/2. Building and sorting
 * all edges for Kruskal costs O(n^2 log n) time and O(n^2) memory; the ARRAY
 * version of Prim is O(n^2) time and O(n) memory - the right tool for dense graphs.
 * Checked against Kruskal on the full edge list.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "dsu.h"
#include "rnd.h"

static int md(const int *a, const int *b) { return abs(a[0] - b[0]) + abs(a[1] - b[1]); }

long long prim_points(int (*p)[2], int n)
{
    long long total = 0;
    int *best = malloc(n * sizeof(int));
    char *in = calloc(n, 1);
    for (int i = 0; i < n; i++) best[i] = 1 << 30;
    best[0] = 0;
    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++) if (!in[i] && (u < 0 || best[i] < best[u])) u = i;
        in[u] = 1;
        total += best[u];
        for (int v = 0; v < n; v++) if (!in[v] && md(p[u], p[v]) < best[v]) best[v] = md(p[u], p[v]);   /* distances on the fly */
    }
    free(best); free(in);
    return total;
}

typedef struct { int w, a, b; } E;
static int cmpE(const void *x, const void *y) { return ((const E *)x)->w - ((const E *)y)->w; }

int main(void)
{
    int p[][2] = {{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}};
    assert(prim_points(p, 5) == 20);
    static int q[300][2];
    static E e[300 * 300 / 2];
    for (int it = 0; it < 100; it++) {
        int n = rnd(1, 300), m = 0;
        for (int i = 0; i < n; i++) { q[i][0] = rnd(-1000, 1000); q[i][1] = rnd(-1000, 1000); }
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) e[m++] = (E){md(q[i], q[j]), i, j};
        qsort(e, m, sizeof(E), cmpE);
        DSU d = dsu_new(n);
        long long want = 0;
        for (int i = 0; i < m; i++) if (dsu_unite(&d, e[i].a, e[i].b)) want += e[i].w;
        dsu_free(&d);
        assert(prim_points(q, n) == want);
    }
    printf("p28 OK\n");
    return 0;
}
