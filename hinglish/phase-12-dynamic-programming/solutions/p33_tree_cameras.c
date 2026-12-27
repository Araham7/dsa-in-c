/* Problem 33: Binary tree cameras. Ek node par camera apne parent, khud ko aur
 *             apne children ko dekhta hai. Minimum cameras taaki har node dekha jaaye?
 * Har node par TEEN states ke saath tree DP (post-order):
 *   a[v] = v par camera HAI (uska poora subtree covered)
 *   b[v] = v par camera nahi, par v ek child se covered hai; subtree covered
 *   c[v] = v par camera nahi aur v abhi covered NAHI (parent ko cover karna hoga); children covered
 *   a = 1 + children par min(a, b, c) ka sum
 *   b = (camera wala kam se kam ek child chuno) - sabse sasta: sum min(a, b) + extra
 *   c = children par b ka sum      (children v ki zaroorat ke bina covered hone chahiye)
 * Jawab = min(a[root], b[root]).
 * Saare camera subsets par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 20
#define INF 1000000
static int L[MAXN], R[MAXN];                           /* children, -1 = koi nahi */

static void dfs(int v, int *a, int *b, int *c)
{
    if (v < 0) { *a = INF; *b = 0; *c = 0; return; }   /* khaali child: "covered", camera nahi rakh sakta */
    int la, lb, lc, ra, rb, rc;
    dfs(L[v], &la, &lb, &lc);
    dfs(R[v], &ra, &rb, &rc);
    int lmin = la < lb ? la : lb, rmin = ra < rb ? ra : rb;
    int lall = lmin < lc ? lmin : lc, rall = rmin < rc ? rmin : rc;
    *a = 1 + lall + rall;
    int best = INF;                                    /* b: kam se kam ek child ke paas camera hai */
    if (la < INF) { int x = la + rmin; if (x < best) best = x; }
    if (ra < INF) { int x = ra + lmin; if (x < best) best = x; }
    *b = best;
    *c = lb + rb;
    if (*c > INF) *c = INF;
}

int min_cameras(int root)
{
    int a, b, c;
    dfs(root, &a, &b, &c);
    return a < b ? a : b;
}

int main(void)
{
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 14);
        for (int v = 0; v < n; v++) L[v] = R[v] = -1;
        int par[MAXN];
        for (int v = 1; v < n; v++) {                  /* random binary tree */
            int p;
            do p = rnd(0, v - 1); while (L[p] >= 0 && R[p] >= 0);
            if (L[p] < 0 && (R[p] >= 0 || rnd(0, 1))) L[p] = v; else R[p] = v;
            par[v] = p;
        }
        int best = n;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1;
            for (int v = 0; v < n && ok; v++) {
                int cov = mask >> v & 1;
                if (v && (mask >> par[v] & 1)) cov = 1;
                if (L[v] >= 0 && (mask >> L[v] & 1)) cov = 1;
                if (R[v] >= 0 && (mask >> R[v] & 1)) cov = 1;
                ok = cov;
            }
            if (ok && __builtin_popcount(mask) < best) best = __builtin_popcount(mask);
        }
        assert(min_cameras(0) == best);
    }
    printf("p33 OK\n");
    return 0;
}
