/* उदाहरण 04: चार interval patterns जो सब "sort, फिर sweep" हैं।
 *   (a) overlapping intervals MERGE करें                     start से sort
 *   (b) MINIMUM REMOVALS ताकि बाकी overlap न करें      end से sort (= n - activity selection)
 *   (c) MINIMUM ROOMS ताकि सभी meetings हो सकें        +1 / -1 events पर sweep
 *   (d) हर interval में एक POINT (सबसे कम points)       end से sort, हर end पर point रखें
 * असल ज़िंदगी: doctor के busy slots merge करना; college को कितने lecture halls चाहिए;
 * सबसे कम security guards ताकि हर shift में एक हो।
 * Intervals closed [s, e] हैं rooms को छोड़कर, जहाँ [s, e) (10 पर ख़त्म होने वाली meeting
 * 10 पर शुरू होने वाली के लिए room ख़ाली करती है)।  हर एक brute force से जाँचा गया।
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
        if (k && a[i].s <= out[k - 1].e) { if (a[i].e > out[k - 1].e) out[k - 1].e = a[i].e; }   /* overlap करते हैं: बढ़ाएँ */
        else out[k++] = a[i];
    }
    return k;
}

int min_removals(Iv *a, int n)                         /* closed intervals: छूना = overlap करना */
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
    for (int i = 0; i < n; i++) {                      /* sorted starts और ends पर two pointers */
        while (j < n && en[j] <= st[i]) { j++; rooms--; }   /* एक room पहले ख़ाली होती है */
        rooms++;
        if (rooms > best) best = rooms;
    }
    free(st); free(en);
    return best;
}

int min_points(Iv *a, int n)                           /* हर closed interval को भेदें */
{
    qsort(a, n, sizeof(Iv), by_end);
    int pts = 0, last = -1000000;
    for (int i = 0; i < n; i++) if (a[i].s > last) { pts++; last = a[i].e; }   /* अभी भेदा नहीं: उसके end पर point */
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
        /* brute (a): covered unit points 2*v और gaps 2*v+1 mark करें */
        char cov[60] = {0};
        for (int i = 0; i < n; i++) for (int p = 2 * x[i].s; p <= 2 * x[i].e; p++) cov[p] = 1;
        int blocks = 0;
        for (int p = 0; p < 60; p++) if (cov[p] && (p == 0 || !cov[p - 1])) blocks++;
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(merge(y, n, out) == blocks);
        /* subsets / points पर brute (b) और (d) */
        int best_keep = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1, cnt = __builtin_popcount(mask);
            for (int i = 0; i < n && ok; i++) for (int j = i + 1; j < n; j++) if ((mask >> i & 1) && (mask >> j & 1) && x[i].s <= x[j].e && x[j].s <= x[i].e) { ok = 0; break; }
            if (ok && cnt > best_keep) best_keep = cnt;
        }
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(min_removals(y, n) == n - best_keep);
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(min_points(y, n) == best_keep);         /* theorem: सबसे कम points = सबसे ज़्यादा disjoint intervals */
        /* brute (c): half-open intervals का किसी भी समय t पर max overlap */
        int most = 0;
        for (int t = 0; t <= 25; t++) { int c = 0; for (int i = 0; i < n; i++) c += x[i].s <= t && t < x[i].e; if (c > most) most = c; }
        assert(min_rooms(x, n) == most);
    }
    printf("interval patterns OK\n");
    return 0;
}
