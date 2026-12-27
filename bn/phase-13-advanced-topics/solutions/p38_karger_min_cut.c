/* সমস্যা 38: Undirected (multi)graph-এর GLOBAL minimum cut: সবচেয়ে কম edge যা
 *             সরালে graph দুই ভাগে ভাগ হয় (network reliability)।
 * KARGER-এর randomised contraction: একটি random edge বাছো, তার দুই প্রান্ত merge করো (একটি DSU),
 * 2টি super-vertex না থাকা পর্যন্ত পুনরাবৃত্তি; তাদের মধ্যের edge একটি cut বানায়।
 * একটি run minimum cut খোঁজে probability >= 2 / (n (n-1))-এ, তাই
 * ~ n^2 ln n বার পুনরাবৃত্তি করে সেরাটি রাখো - মিস করার সম্ভাবনা খুব ক্ষুদ্র হয়।
 * Implementation: প্রতি run-এ edge list একবার shuffle করে সেই ক্রমে contract করো
 * (বাকি random edge বাছার মতোই distribution)।
 * সব 2^(n-1)-টি vertex ভাগে brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

static int par[16];
static int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }

int karger_once(int n, int (*e)[2], int m)
{
    int order[200];
    for (int i = 0; i < m; i++) order[i] = i;
    for (int i = m - 1; i > 0; i--) { int j = rnd(0, i), t = order[i]; order[i] = order[j]; order[j] = t; }
    for (int i = 0; i < n; i++) par[i] = i;
    int comps = n;
    for (int i = 0; i < m && comps > 2; i++) {
        int a = find(e[order[i]][0]), b = find(e[order[i]][1]);
        if (a != b) { par[a] = b; comps--; }
    }
    int cut = 0;
    for (int i = 0; i < m; i++) cut += find(e[i][0]) != find(e[i][1]);
    return cut;
}

int karger(int n, int (*e)[2], int m)
{
    int runs = (int)(n * n * log((double)n + 1)) + 10, best = 1 << 30;
    for (int r = 0; r < runs; r++) { int c = karger_once(n, e, m); if (c < best) best = c; }
    return best;
}

int main(void)
{
    int e[200][2];
    for (int it = 0; it < 300; it++) {
        int n = rnd(2, 10), m = 0;
        for (int v = 1; v < n; v++) { e[m][0] = v; e[m][1] = rnd(0, v - 1); m++; }   /* spanning tree: connected */
        for (int k = rnd(0, 3 * n); k > 0; k--) { int u = rnd(0, n - 1), v = rnd(0, n - 1); if (u != v) { e[m][0] = u; e[m][1] = v; m++; } }
        int want = 1 << 30;
        for (int mask = 1; mask < (1 << (n - 1)); mask++) {   /* vertex n-1 সবসময় "0" দিকে */
            int c = 0;
            for (int i = 0; i < m; i++) c += (mask >> e[i][0] & 1) != (mask >> e[i][1] & 1);
            if (c < want) want = c;
        }
        assert(karger(n, e, m) == want);
    }
    printf("p38 OK\n");
    return 0;
}
