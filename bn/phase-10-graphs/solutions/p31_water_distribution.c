/* সমস্যা 31: n-টি বাড়িতে জল দাও। বাড়ি i well[i]-এ কুয়ো নিতে পারে, বা
 *             pipe-এর দামে অন্য বাড়ি থেকে pipe নিতে পারে। ন্যূনতম মোট খরচ?
 * কৌশল: একটি VIRTUAL vertex 0 যোগ করো (জলের উৎস)। i-তে কুয়ো বানানো = edge
 * 0 - i খরচ well[i]-সহ। এখন উত্তর শুধু n+1টি vertex-এর MST।
 * (একই কৌশল: "power plant-এ জোড়ো বা generator বানাও"।)
 * Brute force দিয়ে যাচাই: কুয়োওয়ালা বাড়ির set বাছো (2^n), তারপর
 * pipe-এ MST যেখানে সব কুয়োওয়ালা বাড়ি আগে থেকেই যুক্ত।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "dsu.h"
#include "rnd.h"

typedef struct { int u, v, w; } E;
static int cmpE(const void *a, const void *b) { return ((const E *)a)->w - ((const E *)b)->w; }

long long supply(int n, const int *well, const E *pipes, int m)   /* বাড়ি 1..n */
{
    E *e = malloc((n + m) * sizeof(E));
    int k = 0;
    for (int i = 1; i <= n; i++) e[k++] = (E){0, i, well[i]};    /* virtual source edge */
    for (int i = 0; i < m; i++) e[k++] = pipes[i];
    qsort(e, k, sizeof(E), cmpE);
    DSU d = dsu_new(n + 1);
    long long total = 0;
    for (int i = 0; i < k; i++) if (dsu_unite(&d, e[i].u, e[i].v)) total += e[i].w;
    dsu_free(&d); free(e);
    return total;
}

int main(void)
{
    int w[] = {0, 1, 2, 2};
    E p[] = {{1, 2, 1}, {2, 3, 1}};
    assert(supply(3, w, p, 2) == 3);
    E pipes[20], sorted[20];
    int well[9];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 8), m = rnd(0, 15);
        for (int i = 1; i <= n; i++) well[i] = rnd(1, 30);
        for (int i = 0; i < m; i++) { pipes[i].u = rnd(1, n); pipes[i].v = rnd(1, n); pipes[i].w = rnd(1, 30); }
        for (int i = 0; i < m; i++) sorted[i] = pipes[i];
        qsort(sorted, m, sizeof(E), cmpE);
        long long best = -1;
        for (int mask = 1; mask < (1 << n); mask++) {  /* অন্তত একটি কুয়ো লাগে */
            DSU d = dsu_new(n + 1);
            long long cost = 0;
            for (int i = 1; i <= n; i++) if (mask >> (i - 1) & 1) { cost += well[i]; dsu_unite(&d, 0, i); }
            for (int i = 0; i < m; i++) if (dsu_unite(&d, sorted[i].u, sorted[i].v)) cost += sorted[i].w;
            if (d.groups == 1 && (best < 0 || cost < best)) best = cost;
            dsu_free(&d);
        }
        assert(supply(n, well, pipes, m) == best);
    }
    printf("p31 OK\n");
    return 0;
}
