/* Problem 25: Many queries "k-th smallest value in a[l..r]" on a fixed array, online.
 * PERSISTENT segment tree over the (compressed) VALUES: version i = counts of values
 * among a[0..i-1]. Each new version copies only the O(log n) nodes on one path.
 * count of values in a[l..r] inside a value range = cnt(version r+1) - cnt(version l),
 * so we walk down both versions together: go left if the left half has >= k values.
 * O((n + q) log n) time and memory. Checked against sorting the range.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXNODE (2000 * 20 + 10)
static int L[MAXNODE], R[MAXNODE], C[MAXNODE], cnt;

static int build_add(int prev, int lo, int hi, int pos)   /* new version = prev with +1 at pos */
{
    int v = ++cnt;
    L[v] = L[prev]; R[v] = R[prev]; C[v] = C[prev] + 1;
    if (lo < hi) {
        int mid = (lo + hi) / 2;
        if (pos <= mid) L[v] = build_add(L[prev], lo, mid, pos); else R[v] = build_add(R[prev], mid + 1, hi, pos);
    }
    return v;
}
static int kth(int a, int b, int lo, int hi, int k)       /* a = version l, b = version r+1 */
{
    while (lo < hi) {
        int mid = (lo + hi) / 2, left = C[L[b]] - C[L[a]];
        if (k <= left) { a = L[a]; b = L[b]; hi = mid; } else { k -= left; a = R[a]; b = R[b]; lo = mid + 1; }
    }
    return lo;
}
static int cmpi(const void *x, const void *y) { return (*(const int *)x > *(const int *)y) - (*(const int *)x < *(const int *)y); }

int main(void)
{
    static int a[2000], vals[2000], root[2001], tmp[2000];
    for (int it = 0; it < 50; it++) {
        int n = rnd(1, 2000);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000000, 1000000) / (rnd(0, 1) ? 1 : 100000);   /* some duplicates */
        memcpy(vals, a, n * sizeof(int));
        qsort(vals, n, sizeof(int), cmpi);
        int m = 0;
        for (int i = 0; i < n; i++) if (!m || vals[i] != vals[m - 1]) vals[m++] = vals[i];   /* compress */
        cnt = 0; L[0] = R[0] = C[0] = 0; root[0] = 0;          /* node 0 = the empty tree (points to itself) */
        for (int i = 0; i < n; i++) {
            int lo = 0, hi = m - 1;
            while (lo < hi) { int mid = (lo + hi) / 2; if (vals[mid] < a[i]) lo = mid + 1; else hi = mid; }
            root[i + 1] = build_add(root[i], 0, m - 1, lo);
        }
        for (int q = 0; q < 500; q++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1), k = rnd(1, r - l + 1);
            memcpy(tmp, a + l, (r - l + 1) * sizeof(int));
            qsort(tmp, r - l + 1, sizeof(int), cmpi);
            assert(vals[kth(root[l], root[r + 1], 0, m - 1, k)] == tmp[k - 1]);
        }
    }
    printf("p25 OK\n");
    return 0;
}
