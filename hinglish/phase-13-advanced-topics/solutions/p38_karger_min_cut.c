/* Problem 38: Undirected (multi)graph ka GLOBAL minimum cut: sabse kam edges jinhe
 *             hataane se graph do hisson mein bat jaata hai (network reliability).
 * KARGER ka randomised contraction: ek random edge chuno, uske dono ends merge karo (ek DSU),
 * jab tak 2 super-vertices na bachein dohraao; unke beech ke edges ek cut banate hain.
 * Ek run minimum cut ko probability >= 2 / (n (n-1)) se dhoondhta hai, isliye
 * ~ n^2 ln n baar dohraao aur best rakho - chookne ka chance bahut chhota ho jaata hai.
 * Implementation: har run mein edge list ek baar shuffle karo aur us kram mein contract karo
 * (bache random edges chunne jaisa hi distribution).
 * Saare 2^(n-1) vertex splits par brute force se jaancha gaya.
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
        for (int mask = 1; mask < (1 << (n - 1)); mask++) {   /* vertex n-1 hamesha "0" side par */
            int c = 0;
            for (int i = 0; i < m; i++) c += (mask >> e[i][0] & 1) != (mask >> e[i][1] & 1);
            if (c < want) want = c;
        }
        assert(karger(n, e, m) == want);
    }
    printf("p38 OK\n");
    return 0;
}
