/* Problem 15: n nodes (1..n) wale tree ko EK extra edge mili. Woh edge return karo jise
 *             hatakar phir tree banaya ja sake; agar kai hon, input mein
 *             AAKHRI wali.
 * Input kram mein union-find: pehli edge jiske dono sire pehle se
 * jude hain cycle band karti hai - aur kyunki input mein theek ek extra edge hai,
 * woh input kram mein us cycle ki aakhri edge hai.
 * Iske khilaaf jaancha: aakhir se har edge hatakar dekho; pehli jiske hatane se
 * tree bache (connected, n-1 edges) woh jawab hai.
 */
#include <stdio.h>
#include <assert.h>
#include "dsu.h"
#include "rnd.h"

int redundant(int n, int (*e)[2], int m)               /* edge index return karta hai */
{
    DSU d = dsu_new(n + 1);
    int ans = -1;
    for (int i = 0; i < m && ans < 0; i++) if (!dsu_unite(&d, e[i][0], e[i][1])) ans = i;
    dsu_free(&d);
    return ans;
}

int main(void)
{
    int a[][2] = {{1, 2}, {1, 3}, {2, 3}}, b[][2] = {{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}};
    assert(redundant(3, a, 3) == 2 && redundant(5, b, 5) == 3);
    int e[30][2];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(3, 25);
        for (int v = 2; v <= n; v++) { e[v - 2][0] = rnd(1, v - 1); e[v - 2][1] = v; }   /* random tree */
        int x = rnd(1, n), y = rnd(1, n);
        while (y == x) y = rnd(1, n);
        e[n - 1][0] = x; e[n - 1][1] = y;              /* extra edge */
        for (int i = n - 1; i > 0; i--) { int j = rnd(0, i); int t0 = e[i][0], t1 = e[i][1]; e[i][0] = e[j][0]; e[i][1] = e[j][1]; e[j][0] = t0; e[j][1] = t1; }
        int want = -1;
        for (int skip = n - 1; skip >= 0 && want < 0; skip--) {
            DSU d = dsu_new(n + 1);
            int ok = 1;
            for (int i = 0; i < n; i++) if (i != skip && !dsu_unite(&d, e[i][0], e[i][1])) ok = 0;
            if (ok && d.groups == 2) want = skip;      /* nodes 1..n ek group mein (+ unused node 0) */
            dsu_free(&d);
        }
        assert(redundant(n, e, n) == want);
    }
    printf("p15 OK\n");
    return 0;
}
