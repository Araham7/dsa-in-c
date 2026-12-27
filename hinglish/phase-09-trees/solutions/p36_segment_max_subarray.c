/* Problem 36: a[l..r] ke andar maximum SUBARRAY sum, point updates ke saath.
 * Kadane (Phase 3) queries mein dobara use nahi ho sakta, par segment tree ho sakta hai agar har
 * node apne segment ke liye CHAAR numbers rakhe:
 *   sum  - kul
 *   pre  - prefix ka best sum          suf - suffix ka best sum
 *   best - kisi bhi subarray ka best sum (non-empty)
 * Merge(L, R):
 *   sum  = L.sum + R.sum
 *   pre  = max(L.pre, L.sum + R.pre)     suf = max(R.suf, R.sum + L.suf)
 *   best = max(L.best, R.best, L.suf + R.pre)   <- jawab beech ko paar kar sakta hai
 * Seekh: segment tree node KOI BHI summary rakh sakta hai jo associatively merge ho.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { long long sum, pre, suf, best; } Info;
static long long mx(long long a, long long b) { return a > b ? a : b; }
static Info leaf(int x) { Info i = {x, x, x, x}; return i; }
static Info merge(Info L, Info R)
{
    Info r;
    r.sum = L.sum + R.sum;
    r.pre = mx(L.pre, L.sum + R.pre);
    r.suf = mx(R.suf, R.sum + L.suf);
    r.best = mx(mx(L.best, R.best), L.suf + R.pre);
    return r;
}

static Info *t; static int n;
static void build(const int *a, int v, int lo, int hi)
{
    if (lo == hi) { t[v] = leaf(a[lo]); return; }
    int mid = (lo + hi) / 2;
    build(a, 2 * v, lo, mid); build(a, 2 * v + 1, mid + 1, hi);
    t[v] = merge(t[2 * v], t[2 * v + 1]);
}
static void update(int v, int lo, int hi, int i, int x)
{
    if (lo == hi) { t[v] = leaf(x); return; }
    int mid = (lo + hi) / 2;
    if (i <= mid) update(2 * v, lo, mid, i, x); else update(2 * v + 1, mid + 1, hi, i, x);
    t[v] = merge(t[2 * v], t[2 * v + 1]);
}
static Info query(int v, int lo, int hi, int l, int r)  /* [l, r], [lo, hi] se overlap karta hai */
{
    if (l <= lo && hi <= r) return t[v];
    int mid = (lo + hi) / 2;
    if (r <= mid) return query(2 * v, lo, mid, l, r);
    if (l > mid) return query(2 * v + 1, mid + 1, hi, l, r);
    return merge(query(2 * v, lo, mid, l, r), query(2 * v + 1, mid + 1, hi, l, r));
}

int main(void)
{
    int a[1000];
    for (int it = 0; it < 30; it++) {
        n = rnd(1, 1000);
        for (int i = 0; i < n; i++) a[i] = rnd(-20, 20);
        t = malloc(4 * n * sizeof(Info));
        build(a, 1, 0, n - 1);
        for (int q = 0; q < 2000; q++) {
            if (rnd(0, 2) == 0) { int i = rnd(0, n - 1), x = rnd(-20, 20); update(1, 0, n - 1, i, x); a[i] = x; }
            else {
                int l = rnd(0, n - 1), r = rnd(l, n - 1);
                long long best = a[l], cur = 0;        /* reference ki tarah slice par Kadane */
                for (int i = l; i <= r; i++) { cur = cur > 0 ? cur + a[i] : a[i]; if (cur > best) best = cur; }
                assert(query(1, 0, n - 1, l, r).best == best);
            }
        }
        free(t);
    }
    printf("p36 OK\n");
    return 0;
}
