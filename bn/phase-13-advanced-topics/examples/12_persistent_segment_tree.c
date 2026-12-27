/* উদাহরণ 12: PERSISTENT segment tree - প্রতিটি পুরোনো version সস্তায় রাখো।
 *
 * Point update একটি root-to-leaf path-এর শুধু O(log n)-টি node বদলায়। তাদের
 * বদলানোর বদলে শুধু সেই node-এর নতুন copy বানাও; বাকি সব আগের version-এর সাথে SHARE
 * হয়। Version v নিজের root রাখে। মেমরি O(n + q log n)।
 * চিরাচরিত ব্যবহার: a[l..r]-এ k-তম ক্ষুদ্রতম সংখ্যা প্রতি query O(log n)-এ:
 *   মান compress করো; version i = a[0..i-1]-এর মানের count;
 *   a[l..r]-এ count = version r+1 বিয়োগ version l (দুটি tree একসাথে চলো আর
 *   বাঁয়ে যাও যদি পার্থক্যে left child-এর >= k উপাদান থাকে)।
 * বাস্তব জীবন: "undo history" / time-travel query ("সকাল 10টায় database কেমন
 * ছিল?"), version control, functional programming language।
 * Subarray sort করে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXNODES (2000 * 20 + 10)
static int L[MAXNODES], R[MAXNODES], cnt[MAXNODES], nn;

static int new_node(int l, int r, int c) { L[nn] = l; R[nn] = r; cnt[nn] = c; return nn++; }

static int insert(int prev, int lo, int hi, int pos)   /* নতুন version-এর root ফেরত দেয় */
{
    int cur = new_node(L[prev], R[prev], cnt[prev] + 1);   /* node copy করো, 1 যোগ করো */
    if (lo < hi) {
        int mid = (lo + hi) / 2;
        if (pos <= mid) L[cur] = insert(L[prev], lo, mid, pos);   /* শুধু একটি child নতুন copy পায় */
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
        for (int i = 0; i < n; i++) if (!m || vals[i] != vals[m - 1]) vals[m++] = vals[i];   /* compress করো */
        nn = 0;
        root[0] = new_node(0, 0, 0);                   /* node 0 = shared ফাঁকা tree (নিজেকে নির্দেশ করে) */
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
