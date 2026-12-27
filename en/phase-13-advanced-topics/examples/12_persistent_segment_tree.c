/* Example 12: PERSISTENT segment tree - keep EVERY old version, cheaply.
 *
 * A point update changes only the O(log n) nodes on one root-to-leaf path. Instead of
 * modifying them, CREATE new copies of just those nodes; everything else is SHARED
 * with the previous version. Version v keeps its own root. Memory O(n + q log n).
 * Classic use: k-th smallest number in a[l..r] in O(log n) per query:
 *   compress values; version i = counts of the values in a[0..i-1];
 *   counts in a[l..r] = version r+1 minus version l (walk both trees together and
 *   go left if the left child has >= k elements in the difference).
 * Real life: "undo history" / time-travel queries ("what did the database look like
 * at 10 am?"), version control, functional programming languages.
 * Checked against sorting the subarray.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXNODES (2000 * 20 + 10)
static int L[MAXNODES], R[MAXNODES], cnt[MAXNODES], nn;

static int new_node(int l, int r, int c) { L[nn] = l; R[nn] = r; cnt[nn] = c; return nn++; }

static int insert(int prev, int lo, int hi, int pos)   /* returns the root of the new version */
{
    int cur = new_node(L[prev], R[prev], cnt[prev] + 1);   /* copy the node, add 1 */
    if (lo < hi) {
        int mid = (lo + hi) / 2;
        if (pos <= mid) L[cur] = insert(L[prev], lo, mid, pos);   /* only ONE child gets a new copy */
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
        for (int i = 0; i < n; i++) if (!m || vals[i] != vals[m - 1]) vals[m++] = vals[i];   /* compress */
        nn = 0;
        root[0] = new_node(0, 0, 0);                   /* node 0 = the shared empty tree (points to itself) */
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
