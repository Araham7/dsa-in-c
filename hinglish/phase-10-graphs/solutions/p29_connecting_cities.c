/* Problem 29: n shehar aur sambhav sadkein (u, v, cost). SAARE shehar jodne ki
 *             minimum kul keemat, ya asambhav ho to -1. Saath mein: MAXIMUM spanning
 *             tree (ghatte kram mein sort) - jaise "sabse mazboot links rakho".
 * DSU ke saath Kruskal; n-1 se kam edges li jaayein to -1.
 * Edge subsets par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "dsu.h"
#include "rnd.h"

typedef struct { int u, v, w; } Road;
static int asc(const void *a, const void *b) { return ((const Road *)a)->w - ((const Road *)b)->w; }
static int desc(const void *a, const void *b) { return ((const Road *)b)->w - ((const Road *)a)->w; }

long long spanning(int n, Road *r, int m, int maximum)
{
    qsort(r, m, sizeof(Road), maximum ? desc : asc);
    DSU d = dsu_new(n);
    long long total = 0;
    int taken = 0;
    for (int i = 0; i < m && taken < n - 1; i++) if (dsu_unite(&d, r[i].u, r[i].v)) { total += r[i].w; taken++; }
    dsu_free(&d);
    return taken == n - 1 ? total : -1;
}

int main(void)
{
    Road a[] = {{0, 1, 5}, {0, 2, 6}, {1, 2, 1}};
    assert(spanning(3, a, 3, 0) == 6 && spanning(3, a, 3, 1) == 11);
    Road r[12];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 7), m = rnd(0, 11);
        for (int i = 0; i < m; i++) { r[i].u = rnd(0, n - 1); r[i].v = rnd(0, n - 1); r[i].w = rnd(1, 20); }
        long long mn = -1, mx = -1;
        for (int mask = 0; mask < (1 << m); mask++) {
            if (__builtin_popcount(mask) != n - 1) continue;
            DSU d = dsu_new(n);
            int ok = 1; long long s = 0;
            for (int i = 0; i < m && ok; i++) if (mask >> i & 1) { if (!dsu_unite(&d, r[i].u, r[i].v)) ok = 0; s += r[i].w; }
            dsu_free(&d);
            if (ok) { if (mn < 0 || s < mn) mn = s; if (s > mx) mx = s; }
        }
        if (n == 1) mn = mx = 0;
        Road c[12];
        for (int i = 0; i < m; i++) c[i] = r[i];
        assert(spanning(n, c, m, 0) == mn);
        for (int i = 0; i < m; i++) c[i] = r[i];
        assert(spanning(n, c, m, 1) == mx);
    }
    printf("p29 OK\n");
    return 0;
}
