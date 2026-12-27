/* Problem 18: Is a point INSIDE, OUTSIDE, or ON THE BOUNDARY of a simple polygon
 *             (possibly non-convex)?
 * Two independent methods must agree:
 *   - RAY CASTING: shoot a ray to the right, count edge crossings (odd = inside),
 *     with the half-open rule (y1 <= py < y2) so vertices are never counted twice
 *   - WINDING NUMBER: add +1 / -1 each time an edge goes up / down past the point
 *     on its left / right side; non-zero = inside
 * Boundary is detected first in both (point on an edge).
 * Polygons are random "star-shaped" ones: vertices sorted by angle around a centre,
 * which are always simple.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

enum { OUT = 0, IN = 1, ON = 2 };

static int on_edge(P a, P b, P p) { return cross(a, b, p) == 0 && dot(p, a, b) <= 0; }

int ray_cast(P *v, int n, P p)
{
    int in = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (on_edge(v[j], v[i], p)) return ON;
        P a = v[j], b = v[i];
        if ((a.y <= p.y) != (b.y <= p.y)) {            /* edge straddles the horizontal line */
            /* x of the crossing > p.x  <=>  sign test without division */
            long long c = cross(a, b, p);
            if ((b.y > a.y) ? c > 0 : c < 0) in ^= 1;
        }
    }
    return in ? IN : OUT;
}

int winding(P *v, int n, P p)
{
    int w = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (on_edge(v[j], v[i], p)) return ON;
        P a = v[j], b = v[i];
        if (a.y <= p.y) { if (b.y > p.y && cross(a, b, p) > 0) w++; }   /* upward, p on the left */
        else if (b.y <= p.y && cross(a, b, p) < 0) w--;                 /* downward, p on the right */
    }
    return w ? IN : OUT;
}

static P cen;
static int cmp_ang(const void *x, const void *y)
{
    const P *a = x, *b = y;
    double t1 = atan2((double)(a->y - cen.y), (double)(a->x - cen.x)), t2 = atan2((double)(b->y - cen.y), (double)(b->x - cen.x));
    if (t1 != t2) return t1 < t2 ? -1 : 1;
    return dist2(*a, cen) < dist2(*b, cen) ? -1 : 1;
}

int main(void)
{
    P v[20];
    P sq[] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    assert(ray_cast(sq, 4, (P){2, 2}) == IN && ray_cast(sq, 4, (P){4, 2}) == ON && ray_cast(sq, 4, (P){5, 2}) == OUT);
    int ins = 0, ons = 0;
    for (int it = 0; it < 5000; it++) {
        int n = rnd(3, 12);
        cen = (P){0, 0};
        for (int i = 0; i < n; i++) { do v[i] = (P){rnd(-10, 10), rnd(-10, 10)}; while (!v[i].x && !v[i].y); }
        qsort(v, n, sizeof(P), cmp_ang);
        int ok = 1;                                    /* skip polygons with repeated angles (could self-touch) */
        for (int i = 0; i < n && ok; i++) if (cross(cen, v[i], v[(i + 1) % n]) <= 0) ok = 0;
        if (!ok) continue;
        for (int q = 0; q < 30; q++) {
            P p = {rnd(-11, 11), rnd(-11, 11)};
            int a = ray_cast(v, n, p), b = winding(v, n, p);
            assert(a == b);
            ins += a == IN; ons += a == ON;
        }
        assert(ray_cast(v, n, cen) == IN);             /* the centre is inside a star polygon */
    }
    assert(ins > 0 && ons > 0);
    printf("p18 OK\n");
    return 0;
}
