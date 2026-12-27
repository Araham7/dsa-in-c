/* Example 09: CONVEX HULL with Andrew's MONOTONE CHAIN in O(n log n).
 *
 * The convex hull is the smallest convex polygon containing all points - imagine a
 * rubber band snapped around nails.
 * 1. sort points by (x, y)
 * 2. build the LOWER hull left to right: while the last two points and the new one
 *    do NOT make a left turn (cross <= 0), pop
 * 3. build the UPPER hull right to left the same way
 * Result: counter-clockwise, no collinear points on the edges.
 * Real life: collision shapes in games, the outline of a set of GPS points, robot
 * motion planning, picking the "frontier" in finance (efficient portfolios).
 * Checked: every point is inside or on the hull, the hull is strictly convex and CCW,
 * and the number of hull edges matches an O(n^3) brute force: a directed pair (a, b)
 * is a hull edge iff every point is left of ab or lies on the segment ab.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static int cmp(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

int convex_hull(P *p, int n, P *h)                     /* returns hull size; p gets sorted */
{
    qsort(p, n, sizeof(P), cmp);
    int m = 0;
    for (int i = 0; i < n; i++) {                      /* skip exact duplicates */
        if (m && p[i].x == p[m - 1].x && p[i].y == p[m - 1].y) continue;
        p[m++] = p[i];
    }
    n = m;
    if (n < 3) { for (int i = 0; i < n; i++) h[i] = p[i]; return n; }
    int k = 0;
    for (int i = 0; i < n; i++) {                      /* lower hull */
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for (int i = n - 2, lower = k + 1; i >= 0; i--) {  /* upper hull */
        while (k >= lower && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    return k - 1;                                      /* the first point was added again at the end */
}

int main(void)
{
    P pts[200], hull[400], orig[200];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 60);
        for (int i = 0; i < n; i++) { pts[i].x = rnd(-10, 10); pts[i].y = rnd(-10, 10); orig[i] = pts[i]; }
        int k = convex_hull(pts, n, hull);
        if (k >= 3) {
            for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], hull[(i + 2) % k]) > 0);   /* strictly convex, CCW */
            for (int j = 0; j < n; j++) for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], orig[j]) >= 0);   /* all inside */
            /* brute force: count directed pairs (a, b) with every other DISTINCT point strictly left, or on segment ab */
            int edges = 0;
            for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
                if (orig[a].x == orig[b].x && orig[a].y == orig[b].y) continue;
                int ok = 1, dup_a = 0, dup_b = 0;
                for (int c = 0; c < a; c++) if (orig[c].x == orig[a].x && orig[c].y == orig[a].y) dup_a = 1;
                for (int c = 0; c < b; c++) if (orig[c].x == orig[b].x && orig[c].y == orig[b].y) dup_b = 1;
                if (dup_a || dup_b) continue;          /* count each distinct point once */
                for (int c = 0; c < n && ok; c++) {
                    long long cr = cross(orig[a], orig[b], orig[c]);
                    if (cr < 0) ok = 0;
                    if (cr == 0) {                     /* collinear points must lie between a and b */
                        long long dot = (orig[c].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[c].y - orig[a].y) * (orig[b].y - orig[a].y);
                        long long len2 = (orig[b].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[b].y - orig[a].y) * (orig[b].y - orig[a].y);
                        if (dot < 0 || dot > len2) ok = 0;
                    }
                }
                edges += ok;
            }
            assert(edges == k);                        /* hull edges (with no collinear stops) */
        }
    }
    printf("convex hull OK\n");
    return 0;
}
