/* উদাহরণ 12: LAZY PROPAGATION-সহ segment tree: range ADD আর range SUM, দুটোই O(log n)।
 *
 * [l, r]-এর প্রতিটি উপাদানে একে একে x যোগ করলে O(n log n) হবে।
 * বদলে, node-এর segment সম্পূর্ণ [l, r]-এর ভেতরে থাকলে:
 *   - তার sum সঙ্গে সঙ্গে update করো:  sum += x * (segment-এর দৈর্ঘ্য)
 *   - lazy[v]-এ "পরে x যোগ করো" লেখো আর থামো (child-এ যেও না)
 * পরে যখনই সেই node-এর নিচে যেতে হয়, আমরা আগে pending
 * add দুটি child-এ PUSH করি।
 * বাস্তব জীবন: শিক্ষিকা পুরো section-কে 5 grace marks দেন - 60টি সারি edit করার
 * বদলে register-এর মলাটে "section B-র জন্য +5" লেখেন;
 * সারি-স্তরের নম্বর update হয় কেউ একজন ছাত্রকে দেখলে তবেই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long *sum, *lazy; int n; } Lazy;

static void apply(Lazy *s, int v, int len, long long x) { s->sum[v] += x * len; s->lazy[v] += x; }
static void push(Lazy *s, int v, int lo, int mid, int hi)
{
    if (!s->lazy[v]) return;
    apply(s, 2 * v, mid - lo + 1, s->lazy[v]);
    apply(s, 2 * v + 1, hi - mid, s->lazy[v]);
    s->lazy[v] = 0;
}

static void add(Lazy *s, int v, int lo, int hi, int l, int r, long long x)
{
    if (r < lo || hi < l) return;
    if (l <= lo && hi <= r) { apply(s, v, hi - lo + 1, x); return; }   /* পুরো segment: অলস হও */
    int mid = (lo + hi) / 2;
    push(s, v, lo, mid, hi);
    add(s, 2 * v, lo, mid, l, r, x);
    add(s, 2 * v + 1, mid + 1, hi, l, r, x);
    s->sum[v] = s->sum[2 * v] + s->sum[2 * v + 1];
}
static long long query(Lazy *s, int v, int lo, int hi, int l, int r)
{
    if (r < lo || hi < l) return 0;
    if (l <= lo && hi <= r) return s->sum[v];
    int mid = (lo + hi) / 2;
    push(s, v, lo, mid, hi);
    return query(s, 2 * v, lo, mid, l, r) + query(s, 2 * v + 1, mid + 1, hi, l, r);
}

int main(void)
{
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 1000);
        Lazy s = {calloc(4 * n, sizeof(long long)), calloc(4 * n, sizeof(long long)), n};   /* সব শূন্য */
        long long *ref = calloc(n, sizeof(long long));
        for (int q = 0; q < 3000; q++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (rnd(0, 1)) {
                long long x = rnd(-100, 100);
                add(&s, 1, 0, n - 1, l, r, x);
                for (int i = l; i <= r; i++) ref[i] += x;
            } else {
                long long want = 0;
                for (int i = l; i <= r; i++) want += ref[i];
                assert(query(&s, 1, 0, n - 1, l, r) == want);
            }
        }
        free(s.sum); free(s.lazy); free(ref);
    }
    printf("lazy segment tree (range add, range sum) OK\n");
    return 0;
}
