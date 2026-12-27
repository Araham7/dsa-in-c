/* Example 11: CLOSEST PAIR of points in the plane in O(n log n).
 *
 * Brute force checks all n^2/2 pairs. Divide and conquer:
 *   1. sort points by x; split at the middle x
 *   2. d = min(closest pair on the left, closest pair on the right)
 *   3. COMBINE: only points within d of the dividing line (the "strip") can do
 *      better. Sorted by y, each strip point needs to be compared with only the
 *      next few points (at most 7) whose y is within d - a geometric packing fact.
 * Keeping the halves sorted by y with a merge (like merge sort) gives O(n log n).
 * Squared distances in long long - no floating point, no sqrt.
 * Real life: air-traffic control (two planes too close), collision detection in
 * games, clustering GPS points.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long d2(P a, P b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }
static int by_x(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

static P *tmp;
/* p[lo..hi) sorted by x on entry; sorted by y on exit; returns best squared distance */
static long long rec(P *p, int lo, int hi)
{
    if (hi - lo <= 3) {                                /* small: brute force, then sort by y */
        long long best = 1LL << 62;
        for (int i = lo; i < hi; i++) for (int j = i + 1; j < hi; j++) if (d2(p[i], p[j]) < best) best = d2(p[i], p[j]);
        for (int i = lo + 1; i < hi; i++) for (int j = i; j > lo && p[j].y < p[j - 1].y; j--) { P t = p[j]; p[j] = p[j - 1]; p[j - 1] = t; }
        return best;
    }
    int mid = (lo + hi) / 2;
    long long midx = p[mid].x;
    long long best = rec(p, lo, mid), r = rec(p, mid, hi);
    if (r < best) best = r;
    int i = lo, j = mid, k = lo;                       /* merge the two halves by y */
    while (i < mid || j < hi) tmp[k++] = (j >= hi || (i < mid && p[i].y <= p[j].y)) ? p[i++] : p[j++];
    for (k = lo; k < hi; k++) p[k] = tmp[k];
    int m = 0;                                         /* the strip, already in y order */
    for (k = lo; k < hi; k++) if ((p[k].x - midx) * (p[k].x - midx) < best) tmp[m++] = p[k];
    for (int a = 0; a < m; a++)
        for (int b = a + 1; b < m && (tmp[b].y - tmp[a].y) * (tmp[b].y - tmp[a].y) < best; b++)
            if (d2(tmp[a], tmp[b]) < best) best = d2(tmp[a], tmp[b]);
    return best;
}

long long closest_pair(P *p, int n)
{
    qsort(p, n, sizeof(P), by_x);
    tmp = malloc(n * sizeof(P));
    long long r = rec(p, 0, n);
    free(tmp);
    return r;
}

int main(void)
{
    static P pts[3000], copy[3000];
    for (int it = 0; it < 200; it++) {
        int n = rnd(2, 3000);
        for (int i = 0; i < n; i++) { pts[i].x = rnd(-100000, 100000); pts[i].y = rnd(-100000, 100000); copy[i] = pts[i]; }
        if (it % 5 == 0) for (int i = 0; i < n; i++) { pts[i].x = rnd(0, 30); copy[i] = pts[i]; }   /* many equal x: stress the split */
        long long want = 1LL << 62;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (d2(copy[i], copy[j]) < want) want = d2(copy[i], copy[j]);
        assert(closest_pair(pts, n) == want);
    }
    printf("closest pair OK\n");
    return 0;
}
