/* Example 12: PERSISTENT segment tree - HAR purana version sasti mein rakho.
 *
 * Point update ek root-to-leaf path ke sirf O(log n) nodes badalta hai. Unhe
 * badalne ki jagah, sirf un nodes ki nayi copies BANAO; baaki sab pichhle version ke saath SHARE
 * hota hai. Version v apna root rakhta hai. Memory O(n + q log n).
 * Classic use: a[l..r] mein k-th smallest number har query O(log n) mein:
 *   values compress karo; version i = a[0..i-1] ki values ke counts;
 *   a[l..r] mein counts = version r+1 minus version l (dono trees par saath chalo aur
 *   left jao agar antar mein left child ke >= k elements hain).
 * Asli zindagi: "undo history" / time-travel queries ("subah 10 baje database kaisa
 * dikhta tha?"), version control, functional programming languages.
 * Subarray ko sort karke jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXNODES (2000 * 20 + 10)
static int L[MAXNODES], R[MAXNODES], cnt[MAXNODES], nn;

static int new_node(int l, int r, int c) { L[nn] = l; R[nn] = r; cnt[nn] = c; return nn++; }

static int insert(int prev, int lo, int hi, int pos)   /* naye version ka root return karta hai */
{
    int cur = new_node(L[prev], R[prev], cnt[prev] + 1);   /* node copy karo, 1 jodo */
    if (lo < hi) {
        int mid = (lo + hi) / 2;
        if (pos <= mid) L[cur] = insert(L[prev], lo, mid, pos);   /* sirf EK child ko nayi copy milti hai */
        else R[cur] = insert(R[prev], mid + 1, hi, pos);
    }
    return cur;
}

static int kth(int u, int v, int lo, int hi, int k)    /* u = version l, v = version r+1 */
{
    while (lo < hi) {
        int mid = (lo + hi) / 2, left = cnt[L[v]] - cnt[L[u]];
        if (k <= left) { u = L[u]; v = L[v]; hi = mid; }
        else { k -= left; u = R[u]; v = R[v]; lo = mid + 1; }
    }
    return lo;
}

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main(void)
{
    int a[2000], vals[2000], root[2001], tmp[2000];
    for (int it = 0; it < 20; it++) {
        int n = rnd(1, 2000), m = 0;
        for (int i = 0; i < n; i++) vals[i] = a[i] = rnd(-1000000, 1000000);
        qsort(vals, n, sizeof(int), cmp);
        for (int i = 0; i < n; i++) if (!m || vals[i] != vals[m - 1]) vals[m++] = vals[i];   /* compress karo */
        nn = 0;
        root[0] = new_node(0, 0, 0);                   /* node 0 = shared khaali tree (khud ko point karta hai) */
        for (int i = 0; i < n; i++) {
            int pos = (int)((int *)bsearch(&a[i], vals, m, sizeof(int), cmp) - vals);
            root[i + 1] = insert(root[i], 0, m - 1, pos);
        }
        for (int q = 0; q < 500; q++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1), k = rnd(1, r - l + 1);
            for (int i = l; i <= r; i++) tmp[i - l] = a[i];
            qsort(tmp, r - l + 1, sizeof(int), cmp);
            assert(vals[kth(root[l], root[r + 1], 0, m - 1, k)] == tmp[k - 1]);
        }
    }
    printf("persistent segment tree OK (k-th smallest in a range)\n");
    return 0;
}
