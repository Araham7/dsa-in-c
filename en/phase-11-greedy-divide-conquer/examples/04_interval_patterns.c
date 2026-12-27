/* Example 04: Four interval patterns that are all "sort, then sweep".
 *   (a) MERGE overlapping intervals                     sort by start
 *   (b) MINIMUM REMOVALS so the rest don't overlap      sort by end (= n - activity selection)
 *   (c) MINIMUM ROOMS so all meetings can happen        sweep over +1 / -1 events
 *   (d) a POINT in every interval (fewest points)       sort by end, put a point at each end
 * Real life: merging a doctor's busy slots; how many lecture halls a college needs;
 * the fewest security guards so every shift has one.
 * Intervals are closed [s, e] except for rooms, where [s, e) (a meeting ending at 10
 * frees the room for one starting at 10).  Each is checked by brute force.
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
        if (k && a[i].s <= out[k - 1].e) { if (a[i].e > out[k - 1].e) out[k - 1].e = a[i].e; }   /* overlaps: extend */
        else out[k++] = a[i];
    }
    return k;
}

int min_removals(Iv *a, int n)                         /* closed intervals: touching = overlapping */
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
    for (int i = 0; i < n; i++) {                      /* two pointers over sorted starts and ends */
        while (j < n && en[j] <= st[i]) { j++; rooms--; }   /* a room frees up first */
        rooms++;
        if (rooms > best) best = rooms;
    }
    free(st); free(en);
    return best;
}

int min_points(Iv *a, int n)                           /* stab every closed interval */
{
    qsort(a, n, sizeof(Iv), by_end);
    int pts = 0, last = -1000000;
    for (int i = 0; i < n; i++) if (a[i].s > last) { pts++; last = a[i].e; }   /* not stabbed yet: point at its end */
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
        /* brute (a): mark covered unit points 2*v and gaps 2*v+1 */
        char cov[60] = {0};
        for (int i = 0; i < n; i++) for (int p = 2 * x[i].s; p <= 2 * x[i].e; p++) cov[p] = 1;
        int blocks = 0;
        for (int p = 0; p < 60; p++) if (cov[p] && (p == 0 || !cov[p - 1])) blocks++;
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(merge(y, n, out) == blocks);
        /* brute (b) and (d) over subsets / points */
        int best_keep = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1, cnt = __builtin_popcount(mask);
            for (int i = 0; i < n && ok; i++) for (int j = i + 1; j < n; j++) if ((mask >> i & 1) && (mask >> j & 1) && x[i].s <= x[j].e && x[j].s <= x[i].e) { ok = 0; break; }
            if (ok && cnt > best_keep) best_keep = cnt;
        }
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(min_removals(y, n) == n - best_keep);
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(min_points(y, n) == best_keep);         /* theorem: fewest points = most disjoint intervals */
        /* brute (c): max overlap at any time t of half-open intervals */
        int most = 0;
        for (int t = 0; t <= 25; t++) { int c = 0; for (int i = 0; i < n; i++) c += x[i].s <= t && t < x[i].e; if (c > most) most = c; }
        assert(min_rooms(x, n) == most);
    }
    printf("interval patterns OK\n");
    return 0;
}
