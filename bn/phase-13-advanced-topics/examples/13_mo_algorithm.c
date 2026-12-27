/* উদাহরণ 13: SQRT DECOMPOSITION আর MO's ALGORITHM (offline range query)।
 *
 * (a) Sqrt decomposition: অ্যারে ~sqrt(n) আকারের block-এ ভাঙো, প্রতিটি
 *     block-এর যোগফল রাখো। Range query = আংশিক block + পুরো block: O(sqrt n);
 *     point update: O(1)। সহজ, নমনীয়, অনেক সমস্যায় যথেষ্ট।
 * (b) Mo's algorithm: "merge করা কঠিন" কিন্তু একটি উপাদান দিয়ে
 *     update সহজ এমন কিছুর অনেক query [l, r]-এর উত্তর দাও (এখানে: আলাদা মানের সংখ্যা)।
 *     Query (l-এর block, তারপর r) অনুযায়ী sort করো; query-র মধ্যে দুটি pointer l, r সরাও,
 *     একবারে একটি উপাদান যোগ/বাদ দিয়ে। মোট pointer চলন O((n + q) sqrt n)।
 * বাস্তব জীবন: log-এর ওপর offline analytics ("অবস্থান l আর r-এর মধ্যে কতজন
 * আলাদা user?") যখন সব প্রশ্ন আগেই পাওয়া যায়।
 * Brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* (a) */
typedef struct { int *a, *blk, n, B; } Sqrt;
Sqrt sq_new(const int *a, int n)
{
    Sqrt s; s.n = n; s.B = (int)sqrt((double)n) + 1;
    s.a = malloc(n * sizeof(int)); s.blk = calloc(n / s.B + 1, sizeof(int));
    for (int i = 0; i < n; i++) { s.a[i] = a[i]; s.blk[i / s.B] += a[i]; }
    return s;
}
void sq_set(Sqrt *s, int i, int v) { s->blk[i / s->B] += v - s->a[i]; s->a[i] = v; }
long long sq_sum(const Sqrt *s, int l, int r)
{
    long long t = 0;
    while (l <= r && l % s->B) t += s->a[l++];         /* বাঁ আংশিক block */
    while (l + s->B - 1 <= r) { t += s->blk[l / s->B]; l += s->B; }   /* পুরো block */
    while (l <= r) t += s->a[l++];                     /* ডান আংশিক block */
    return t;
}

/* (b) */
typedef struct { int l, r, id; } Q;
static int BS;
static int cmpq(const void *x, const void *y)
{
    const Q *a = x, *b = y;
    if (a->l / BS != b->l / BS) return a->l / BS - b->l / BS;
    return (a->l / BS) % 2 ? b->r - a->r : a->r - b->r;   /* পর্যায়ক্রমিক block-এ r zig-zag: কম চলন */
}
void mo_distinct(const int *a, int n, Q *q, int nq, int *ans, int maxv)
{
    BS = (int)sqrt((double)n) + 1;
    qsort(q, nq, sizeof(Q), cmpq);
    int *cnt = calloc(maxv + 1, sizeof(int)), cl = 0, cr = -1, distinct = 0;
    for (int i = 0; i < nq; i++) {
        while (cr < q[i].r) if (cnt[a[++cr]]++ == 0) distinct++;
        while (cr > q[i].r) if (--cnt[a[cr--]] == 0) distinct--;
        while (cl < q[i].l) if (--cnt[a[cl++]] == 0) distinct--;
        while (cl > q[i].l) if (cnt[a[--cl]]++ == 0) distinct++;
        ans[q[i].id] = distinct;
    }
    free(cnt);
}

int main(void)
{
    int a[3000], ans[2000];
    Q q[2000];
    for (int it = 0; it < 20; it++) {
        int n = rnd(1, 3000);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 100);
        Sqrt s = sq_new(a, n);
        for (int t = 0; t < 2000; t++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (rnd(0, 1)) { int i = rnd(0, n - 1), v = rnd(0, 100); sq_set(&s, i, v); a[i] = v; }
            else { long long w = 0; for (int i = l; i <= r; i++) w += a[i]; assert(sq_sum(&s, l, r) == w); }
        }
        free(s.a); free(s.blk);
        int nq = rnd(1, 2000);
        for (int i = 0; i < nq; i++) { q[i].l = rnd(0, n - 1); q[i].r = rnd(q[i].l, n - 1); q[i].id = i; }
        Q copy[2000];
        for (int i = 0; i < nq; i++) copy[i] = q[i];
        mo_distinct(a, n, q, nq, ans, 100);
        for (int i = 0; i < nq; i++) {
            char seen[101] = {0}; int d = 0;
            for (int k = copy[i].l; k <= copy[i].r; k++) if (!seen[a[k]]++) d++;
            assert(ans[i] == d);
        }
    }
    printf("sqrt decomposition and Mo's algorithm OK\n");
    return 0;
}
