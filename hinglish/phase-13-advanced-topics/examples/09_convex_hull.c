/* Example 09: Andrew's MONOTONE CHAIN se O(n log n) mein CONVEX HULL.
 *
 * Convex hull saare points ko samaane wala sabse chhota convex polygon hai - socho
 * keelon ke chaaron taraf kheencha rubber band.
 * 1. points ko (x, y) se sort karo
 * 2. LOWER hull left se right banao: jab tak aakhri do points aur naya point
 *    left turn NAHI banate (cross <= 0), pop karo
 * 3. UPPER hull right se left usi tarah banao
 * Result: counter-clockwise, edges par koi collinear points nahi.
 * Asli zindagi: games mein collision shapes, GPS points ke set ki outline, robot
 * motion planning, finance mein "frontier" chunna (efficient portfolios).
 * Jaancha: har point hull ke andar ya us par hai, hull sakhti se convex aur CCW hai,
 * aur hull edges ki sankhya O(n^3) brute force se match karti hai: directed pair (a, b)
 * hull edge hai agar har point ab ke left mein ho ya segment ab par ho.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static int cmp(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

int convex_hull(P *p, int n, P *h)                     /* hull size return karta hai; p sort ho jaata hai */
{
    qsort(p, n, sizeof(P), cmp);
    int m = 0;
    for (int i = 0; i < n; i++) {                      /* exact duplicates chhodo */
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
    return k - 1;                                      /* pehla point aakhir mein phir se jud gaya */
}

int main(void)
{
    P pts[200], hull[400], orig[200];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 60);
        for (int i = 0; i < n; i++) { pts[i].x = rnd(-10, 10); pts[i].y = rnd(-10, 10); orig[i] = pts[i]; }
        int k = convex_hull(pts, n, hull);
        if (k >= 3) {
            for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], hull[(i + 2) % k]) > 0);   /* sakhti se convex, CCW */
            for (int j = 0; j < n; j++) for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], orig[j]) >= 0);   /* sab andar */
            /* brute force: woh directed pairs (a, b) gino jahan har doosra ALAG point sakhti se left mein ho, ya segment ab par */
            int edges = 0;
            for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
                if (orig[a].x == orig[b].x && orig[a].y == orig[b].y) continue;
                int ok = 1, dup_a = 0, dup_b = 0;
                for (int c = 0; c < a; c++) if (orig[c].x == orig[a].x && orig[c].y == orig[a].y) dup_a = 1;
                for (int c = 0; c < b; c++) if (orig[c].x == orig[b].x && orig[c].y == orig[b].y) dup_b = 1;
                if (dup_a || dup_b) continue;          /* har alag point ek baar gino */
                for (int c = 0; c < n && ok; c++) {
                    long long cr = cross(orig[a], orig[b], orig[c]);
                    if (cr < 0) ok = 0;
                    if (cr == 0) {                     /* collinear points a aur b ke beech hone chahiye */
                        long long dot = (orig[c].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[c].y - orig[a].y) * (orig[b].y - orig[a].y);
                        long long len2 = (orig[b].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[b].y - orig[a].y) * (orig[b].y - orig[a].y);
                        if (dot < 0 || dot > len2) ok = 0;
                    }
                }
                edges += ok;
            }
            assert(edges == k);                        /* hull edges (bina collinear stops ke) */
        }
    }
    printf("convex hull OK\n");
    return 0;
}
