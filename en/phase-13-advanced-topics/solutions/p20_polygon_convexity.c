/* Problem 20: Is a polygon (vertices in order) CONVEX?
 * Walk around it: every turn cross(v[i], v[i+1], v[i+2]) must have the SAME sign
 * (zeros = collinear vertices are allowed). One left turn and one right turn = not
 * convex. Also reject polygons that wind around more than once (a "star" pentagram
 * turns the same way at every vertex!) by checking the total angle sum: the edge
 * directions must go around exactly once - we count how many times the edge
 * direction crosses the positive x-axis direction.
 * Checked: shuffled point sets vs their hull (convex iff the polygon IS the hull,
 * i.e. every vertex is on the hull boundary and the order matches).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

static int half(P d) { return d.y < 0 || (d.y == 0 && d.x < 0); }   /* which half-plane the direction is in */

int is_convex(P *v, int n)
{
    int pos = 0, neg = 0;
    for (int i = 0; i < n; i++) {
        long long c = cross(v[i], v[(i + 1) % n], v[(i + 2) % n]);
        pos |= c > 0; neg |= c < 0;
    }
    if (pos && neg) return 0;
    if (!pos && !neg) return 0;                        /* everything on one line: degenerate */
    int wraps = 0;                                     /* direction changes from lower to upper half = one full turn */
    for (int i = 0; i < n; i++) {
        P d1 = {v[(i + 1) % n].x - v[i].x, v[(i + 1) % n].y - v[i].y};
        P d2 = {v[(i + 2) % n].x - v[(i + 1) % n].x, v[(i + 2) % n].y - v[(i + 1) % n].y};
        if (!d1.x && !d1.y) return 0;                  /* repeated vertex */
        if (pos ? half(d1) && !half(d2) : !half(d1) && half(d2)) wraps++;
    }
    return wraps == 1;
}

int main(void)
{
    P sq[] = {{0, 0}, {2, 0}, {2, 2}, {0, 2}}, arrow[] = {{0, 0}, {4, 2}, {0, 4}, {1, 2}};
    P star[] = {{0, 3}, {2, -3}, {-3, 1}, {3, 1}, {-2, -3}};   /* pentagram: all turns the same way */
    assert(is_convex(sq, 4) && !is_convex(arrow, 4) && !is_convex(star, 5));
    P v[8];
    int conv = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(3, 7);
        for (int i = 0; i < n; i++) v[i] = (P){rnd(-4, 4), rnd(-4, 4)};
        /* brute force: convex iff no vertex is strictly inside the triangle/other side, i.e.
           for every edge, all other vertices are on one side (same side for all edges),
           and no two edges cross. */
        int ok = 1, dir = 0;
        for (int i = 0; i < n && ok; i++) {
            if (v[i].x == v[(i + 1) % n].x && v[i].y == v[(i + 1) % n].y) ok = 0;
            for (int j = 0; j < n && ok; j++) {
                int s = sgn(cross(v[i], v[(i + 1) % n], v[j]));
                if (s && dir && s != dir) ok = 0;
                if (s) dir = s;
            }
        }
        if (!dir) ok = 0;
        assert(is_convex(v, n) == ok);
        conv += ok;
    }
    assert(conv > 100);
    printf("p20 OK\n");
    return 0;
}
