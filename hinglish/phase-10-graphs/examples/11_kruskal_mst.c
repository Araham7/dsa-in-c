/* Example 11: KRUSKAL ke saath MINIMUM SPANNING TREE.
 *
 * Spanning tree: saare vertices ko jodne wali V-1 edges, koi cycles nahi.
 * MST: sabse kam kul weight wala spanning tree.
 * Kruskal: edges ko weight se sort karo; edge lo agar woh do ALAG
 * components ko jode (union-find batata hai), chhodo agar woh cycle band kare.
 * O(E log E). Greedy kyun kaam karta hai: CUT property - kisi bhi cut ko paar karne wali
 * sabse halki edge lena surakshit hai.
 * Asli zindagi: sabse kam kul lambai se saare gaon jodne ke liye cable / paani ke pipe / sadkein
 * bichhana; clustering (aakhri k-1 edges se pehle ruko -> k clusters).
 * Saare edge subsets par brute force se jaancha gaya (chhote graphs).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int u, v, w; } Edge;
static int by_w(const void *a, const void *b) { return ((const Edge *)a)->w - ((const Edge *)b)->w; }
static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

/* kul weight return karta hai, ya graph disconnected ho to -1; used[] chuni edges mark karta hai */
long long kruskal(Edge *e, int m, int n, int *chosen_count)
{
    qsort(e, m, sizeof *e, by_w);
    int *p = malloc(n * sizeof(int)), taken = 0;
    for (int i = 0; i < n; i++) p[i] = i;
    long long total = 0;
    for (int i = 0; i < m && taken < n - 1; i++) {
        int a = find(p, e[i].u), b = find(p, e[i].v);
        if (a == b) continue;                          /* cycle bana dega */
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
    /* gaon demo */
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
        for (int mask = 0; mask < (1 << m); mask++) {  /* theek n-1 edges ke subsets jo sab kuch jodte hain */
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
