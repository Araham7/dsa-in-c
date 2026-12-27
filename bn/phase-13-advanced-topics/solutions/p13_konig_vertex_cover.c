/* সমস্যা 13: Bipartite graph-এর minimum VERTEX COVER (সবচেয়ে কম পাহারাদার, left বা right
 *             vertex-এ দাঁড়িয়ে, যাতে প্রতিটি edge-এর এক প্রান্তে পাহারাদার থাকে)।
 * Konig's theorem: |min vertex cover| = |max matching|। গঠন:
 *   1. maximum matching খোঁজো (Kuhn)
 *   2. প্রতিটি UNMATCHED left vertex থেকে alternating path ধরে চলো
 *      (non-matching edge-এ left -> right, matching edge-এ right -> left);
 *      visited set-কে Z বলো
 *   3. cover = (Z-এ নেই এমন left vertex) + (Z-এ থাকা right vertex)
 * যাচাই: cover বৈধ, আকার = matching, আর brute-force ন্যূনতমের সমান।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MX 8
static int adj[MX][MX], nl, nr, mr[MX], ml[MX], seen[MX];

static int aug(int u)
{
    for (int v = 0; v < nr; v++) if (adj[u][v] && !seen[v]) { seen[v] = 1; if (mr[v] < 0 || aug(mr[v])) { mr[v] = u; ml[u] = v; return 1; } }
    return 0;
}

int konig(int *coverL, int *coverR)
{
    memset(mr, -1, sizeof mr); memset(ml, -1, sizeof ml);
    int k = 0;
    for (int u = 0; u < nl; u++) { memset(seen, 0, sizeof seen); k += aug(u); }
    int zl[MX] = {0}, zr[MX] = {0}, q[MX], h = 0, t = 0;
    for (int u = 0; u < nl; u++) if (ml[u] < 0) { zl[u] = 1; q[t++] = u; }
    while (h < t) {
        int u = q[h++];
        for (int v = 0; v < nr; v++) if (adj[u][v] && !zr[v] && ml[u] != v) {
            zr[v] = 1;
            if (mr[v] >= 0 && !zl[mr[v]]) { zl[mr[v]] = 1; q[t++] = mr[v]; }   /* matching edge ধরে ফেরত */
        }
    }
    for (int u = 0; u < nl; u++) coverL[u] = !zl[u];
    for (int v = 0; v < nr; v++) coverR[v] = zr[v];
    return k;
}

int main(void)
{
    int cl[MX], cr[MX];
    for (int it = 0; it < 3000; it++) {
        nl = rnd(1, 7); nr = rnd(1, 7);
        int p = rnd(1, 5);
        for (int u = 0; u < nl; u++) for (int v = 0; v < nr; v++) adj[u][v] = rnd(0, 9) < p;
        int k = konig(cl, cr), size = 0;
        for (int u = 0; u < nl; u++) size += cl[u];
        for (int v = 0; v < nr; v++) size += cr[v];
        assert(size == k);
        for (int u = 0; u < nl; u++) for (int v = 0; v < nr; v++) if (adj[u][v]) assert(cl[u] || cr[v]);
        int best = 99, V = nl + nr;
        for (int mask = 0; mask < (1 << V); mask++) {
            int ok = 1;
            for (int u = 0; u < nl && ok; u++) for (int v = 0; v < nr && ok; v++) if (adj[u][v] && !(mask >> u & 1) && !(mask >> (nl + v) & 1)) ok = 0;
            if (ok && __builtin_popcount(mask) < best) best = __builtin_popcount(mask);
        }
        assert(best == k);
    }
    printf("p13 OK\n");
    return 0;
}
