/* উদাহরণ 04: চারটি interval pattern যা সব "sort, তারপর sweep"।
 *   (a) overlapping interval MERGE করো                     start অনুযায়ী sort
 *   (b) MINIMUM REMOVALS যাতে বাকিরা overlap না করে      end অনুযায়ী sort (= n - activity selection)
 *   (c) MINIMUM ROOMS যাতে সব meeting হতে পারে        +1 / -1 event-এ sweep
 *   (d) প্রতিটি interval-এ একটি POINT (সবচেয়ে কম বিন্দু)       end অনুযায়ী sort, প্রতিটি end-এ বিন্দু রাখো
 * বাস্তব জীবন: ডাক্তারের ব্যস্ত slot merge করা; কলেজের কতগুলো lecture hall লাগবে;
 * সবচেয়ে কম security guard যাতে প্রতিটি shift-এ একজন থাকে।
 * Interval closed [s, e], rooms বাদে, যেখানে [s, e) (10-এ শেষ হওয়া meeting
 * 10-এ শুরু হওয়াটির জন্য ঘর খালি করে)।  প্রতিটি brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int s, e; } Iv;
static int by_start(const void *a, const void *b) { const Iv *x = a, *y = b; return x->s != y->s ? x->s - y->s : x->e - y->e; }
static int by_end(const void *a, const void *b) { return ((const Iv *)a)->e - ((const Iv *)b)->e; }
static int cmpi(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int merge(Iv *a, int n, Iv *out)
{
    qsort(a, n, sizeof(Iv), by_start);
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (k && a[i].s <= out[k - 1].e) { if (a[i].e > out[k - 1].e) out[k - 1].e = a[i].e; }   /* overlap করে: বাড়াও */
        else out[k++] = a[i];
    }
    return k;
}

int min_removals(Iv *a, int n)                         /* closed interval: ছোঁয়া = overlap */
{
    qsort(a, n, sizeof(Iv), by_end);
    int kept = 0, last = -1000000;
    for (int i = 0; i < n; i++) if (a[i].s > last) { kept++; last = a[i].e; }
    return n - kept;
}

int min_rooms(const Iv *a, int n)                      /* half-open [s, e) */
{
    int *st = malloc((n + 1) * sizeof(int)), *en = malloc((n + 1) * sizeof(int)), rooms = 0, best = 0, j = 0;
    for (int i = 0; i < n; i++) { st[i] = a[i].s; en[i] = a[i].e; }
    qsort(st, n, sizeof(int), cmpi); qsort(en, n, sizeof(int), cmpi);
    for (int i = 0; i < n; i++) {                      /* sorted start আর end-এ two pointers */
        while (j < n && en[j] <= st[i]) { j++; rooms--; }   /* একটি ঘর আগে খালি হয় */
        rooms++;
        if (rooms > best) best = rooms;
    }
    free(st); free(en);
    return best;
}

int min_points(Iv *a, int n)                           /* প্রতিটি closed interval বিদ্ধ করো */
{
    qsort(a, n, sizeof(Iv), by_end);
    int pts = 0, last = -1000000;
    for (int i = 0; i < n; i++) if (a[i].s > last) { pts++; last = a[i].e; }   /* এখনো বিদ্ধ নয়: তার end-এ বিন্দু */
    return pts;
}

int main(void)
{
    Iv a[] = {{1, 3}, {2, 6}, {8, 10}, {15, 18}}, out[16];
    assert(merge(a, 4, out) == 3 && out[0].e == 6);
    Iv x[12], y[12];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 10);
        for (int i = 0; i < n; i++) { x[i].s = rnd(0, 15); x[i].e = x[i].s + rnd(1, 6); }
        /* brute (a): ঢাকা unit বিন্দু 2*v আর ফাঁক 2*v+1 mark করো */
        char cov[60] = {0};
        for (int i = 0; i < n; i++) for (int p = 2 * x[i].s; p <= 2 * x[i].e; p++) cov[p] = 1;
        int blocks = 0;
        for (int p = 0; p < 60; p++) if (cov[p] && (p == 0 || !cov[p - 1])) blocks++;
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(merge(y, n, out) == blocks);
        /* subset / বিন্দুতে brute (b) আর (d) */
        int best_keep = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1, cnt = __builtin_popcount(mask);
            for (int i = 0; i < n && ok; i++) for (int j = i + 1; j < n; j++) if ((mask >> i & 1) && (mask >> j & 1) && x[i].s <= x[j].e && x[j].s <= x[i].e) { ok = 0; break; }
            if (ok && cnt > best_keep) best_keep = cnt;
        }
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(min_removals(y, n) == n - best_keep);
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(min_points(y, n) == best_keep);         /* উপপাদ্য: সবচেয়ে কম বিন্দু = সবচেয়ে বেশি disjoint interval */
        /* brute (c): half-open interval-এর যেকোনো সময় t-তে max overlap */
        int most = 0;
        for (int t = 0; t <= 25; t++) { int c = 0; for (int i = 0; i < n; i++) c += x[i].s <= t && t < x[i].e; if (c > most) most = c; }
        assert(min_rooms(x, n) == most);
    }
    printf("interval patterns OK\n");
    return 0;
}
