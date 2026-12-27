/* प्रश्न 33: Binary tree cameras। एक node पर camera अपने parent, ख़ुद को और
 *             अपने children को देखता है। न्यूनतम cameras ताकि हर node देखा जाए?
 * हर node पर तीन states के साथ tree DP (post-order):
 *   a[v] = v पर camera है (उसका पूरा subtree covered)
 *   b[v] = v पर camera नहीं, पर v एक child से covered है; subtree covered
 *   c[v] = v पर camera नहीं और v अभी covered नहीं (parent को cover करना होगा); children covered
 *   a = 1 + children पर min(a, b, c) का sum
 *   b = (camera वाला कम से कम एक child चुनें) - सबसे सस्ता: sum min(a, b) + extra
 *   c = children पर b का sum      (children v की ज़रूरत के बिना covered होने चाहिए)
 * उत्तर = min(a[root], b[root])।
 * सभी camera subsets पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 20
#define INF 1000000
static int L[MAXN], R[MAXN];                           /* children, -1 = कोई नहीं */

static void dfs(int v, int *a, int *b, int *c)
{
    if (v < 0) { *a = INF; *b = 0; *c = 0; return; }   /* ख़ाली child: "covered", camera नहीं रख सकता */
    int la, lb, lc, ra, rb, rc;
    dfs(L[v], &la, &lb, &lc);
    dfs(R[v], &ra, &rb, &rc);
    int lmin = la < lb ? la : lb, rmin = ra < rb ? ra : rb;
    int lall = lmin < lc ? lmin : lc, rall = rmin < rc ? rmin : rc;
    *a = 1 + lall + rall;
    int best = INF;                                    /* b: कम से कम एक child के पास camera है */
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
