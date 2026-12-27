/* সমস্যা 25: নির্দিষ্ট অ্যারেতে অনেক query "a[l..r]-এ k-তম ক্ষুদ্রতম মান", online।
 * (Compressed) মানের ওপর PERSISTENT segment tree: version i = a[0..i-1]-এ মানের
 * count। প্রতিটি নতুন version একটি path-এর শুধু O(log n)-টি node copy করে।
 * মান পরিসরের মধ্যে a[l..r]-এ মানের সংখ্যা = cnt(version r+1) - cnt(version l),
 * তাই দুটি version একসাথে নামি: left half-এ >= k মান থাকলে বাঁয়ে যাও।
 * O((n + q) log n) সময় আর মেমরি। পরিসর sort করে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXNODE (2000 * 20 + 10)
static int L[MAXNODE], R[MAXNODE], C[MAXNODE], cnt;

static int build_add(int prev, int lo, int hi, int pos)   /* নতুন version = prev, pos-এ +1 সহ */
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
        for (int i = 0; i < n; i++) a[i] = rnd(-1000000, 1000000) / (rnd(0, 1) ? 1 : 100000);   /* কিছু duplicate */
        memcpy(vals, a, n * sizeof(int));
        qsort(vals, n, sizeof(int), cmpi);
        int m = 0;
        for (int i = 0; i < n; i++) if (!m || vals[i] != vals[m - 1]) vals[m++] = vals[i];   /* compress করো */
        cnt = 0; L[0] = R[0] = C[0] = 0; root[0] = 0;          /* node 0 = ফাঁকা tree (নিজেকে নির্দেশ করে) */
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
