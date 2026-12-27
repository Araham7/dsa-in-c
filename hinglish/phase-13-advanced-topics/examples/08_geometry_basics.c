/* Example 08: COMPUTATIONAL GEOMETRY basics - sab INTEGERS ke saath (exact, koi epsilon nahi).
 *
 *   CROSS PRODUCT  cross(O, A, B) = (A - O) x (B - O) = (Ax-Ox)(By-Oy) - (Ay-Oy)(Bx-Ox)
 *     > 0: O -> A -> B LEFT mudta hai (counter-clockwise), < 0: right, 0: collinear.
 *     |cross| = triangle OAB ka do guna area.
 *   SEGMENT INTERSECTION: segments AB aur CD cross karte hain agar C aur D AB ke alag
 *     taraf hon AUR A aur B CD ke alag taraf hon (plus collinear special cases).
 *   POLYGON AREA (shoelace): 2 * area = | edges par x_i y_{i+1} - x_{i+1} y_i ka sum |
 *   POINT IN POLYGON: right ki taraf ray ke crossings gino (odd = andar).
 * Asli zindagi: GIS / maps (kya yeh GPS point city boundary ke andar hai?), CAD, games,
 * robot path planning, PCB design-rule checks (kya do traces intersect karte hain?).
 * Jaancha: intersection ko brute-force rational parametric test se; point in
 * polygon rectangles par (saaf sach); area rectangles aur triangles par.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
long long cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static int sgn(long long v) { return (v > 0) - (v < 0); }
static int on_segment(P a, P b, P p)                   /* p ab ke saath collinear: kya beech mein hai? */
{
    return (p.x >= (a.x < b.x ? a.x : b.x)) && (p.x <= (a.x > b.x ? a.x : b.x)) && (p.y >= (a.y < b.y ? a.y : b.y)) && (p.y <= (a.y > b.y ? a.y : b.y));
}

int segments_intersect(P a, P b, P c, P d)             /* chhoona bhi intersect ginta hai */
{
    int d1 = sgn(cross(a, b, c)), d2 = sgn(cross(a, b, d)), d3 = sgn(cross(c, d, a)), d4 = sgn(cross(c, d, b));
    if (d1 * d2 < 0 && d3 * d4 < 0) return 1;          /* proper crossing */
    if (d1 == 0 && on_segment(a, b, c)) return 1;      /* ek endpoint doosre segment par hai */
    if (d2 == 0 && on_segment(a, b, d)) return 1;
    if (d3 == 0 && on_segment(c, d, a)) return 1;
    if (d4 == 0 && on_segment(c, d, b)) return 1;
    return 0;
}

long long twice_area(const P *p, int n)
{
    long long s = 0;
    for (int i = 0; i < n; i++) { int j = (i + 1) % n; s += p[i].x * p[j].y - p[j].x * p[i].y; }
    return s < 0 ? -s : s;
}

int point_in_polygon(const P *p, int n, P q)           /* 1 andar, 0 bahar, 2 boundary par */
{
    int inside = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (cross(p[j], p[i], q) == 0 && on_segment(p[j], p[i], q)) return 2;
        if ((p[i].y > q.y) != (p[j].y > q.y)) {        /* edge q se guzarne wali horizontal line ke dono taraf hai */
            /* crossing ka x > q.x ?  division ke bina compare: sign edge direction par nirbhar hai */
            long long lhs = (q.x - p[i].x) * (p[j].y - p[i].y), rhs = (p[j].x - p[i].x) * (q.y - p[i].y);
            if (p[j].y > p[i].y ? lhs < rhs : lhs > rhs) inside ^= 1;
        }
    }
    return inside;
}

/* brute: segments a + t(b - a), c + u(d - c), 0 <= t, u <= 1 ki tarah, exact fractions se hal kiye; plus collinear overlap */
static int brute_intersect(P a, P b, P c, P d)
{
    long long rx = b.x - a.x, ry = b.y - a.y, sx = d.x - c.x, sy = d.y - c.y;
    long long den = rx * sy - ry * sx, qpx = c.x - a.x, qpy = c.y - a.y;
    if (den == 0) {                                    /* parallel: sirf collinear aur overlapping hon to intersect */
        if (qpx * ry - qpy * rx != 0) return 0;
        /* collinear: line par 1-D intervals [lo1, hi1], [lo2, hi2] ki tarah project karo aur overlap test karo */
        int use_x = rx != 0 || sx != 0;
        long long a1 = use_x ? a.x : a.y, b1 = use_x ? b.x : b.y, c1 = use_x ? c.x : c.y, d1 = use_x ? d.x : d.y;
        long long lo1 = a1 < b1 ? a1 : b1, hi1 = a1 < b1 ? b1 : a1, lo2 = c1 < d1 ? c1 : d1, hi2 = c1 < d1 ? d1 : c1;
        return lo1 <= hi2 && lo2 <= hi1;
    }
    long long tn = qpx * sy - qpy * sx, un = qpx * ry - qpy * rx;   /* t = tn/den, u = un/den */
    if (den < 0) { den = -den; tn = -tn; un = -un; }
    return tn >= 0 && tn <= den && un >= 0 && un <= den;
}

int main(void)
{
    P o = {0, 0}, a = {1, 0}, b = {0, 1};
    assert(cross(o, a, b) > 0 && cross(o, b, a) < 0);
    for (int it = 0; it < 200000; it++) {
        P p[4];
        for (int i = 0; i < 4; i++) { p[i].x = rnd(-5, 5); p[i].y = rnd(-5, 5); }
        if (p[0].x == p[1].x && p[0].y == p[1].y) continue;   /* brute force ke liye degenerate segments chhodo */
        if (p[2].x == p[3].x && p[2].y == p[3].y) continue;
        assert(segments_intersect(p[0], p[1], p[2], p[3]) == brute_intersect(p[0], p[1], p[2], p[3]));
    }
    for (int it = 0; it < 2000; it++) {                /* axis-aligned rectangles: sach aasaan hai */
        long long x1 = rnd(-20, 0), x2 = rnd(1, 20), y1 = rnd(-20, 0), y2 = rnd(1, 20);
        P r[4] = {{x1, y1}, {x2, y1}, {x2, y2}, {x1, y2}};
        assert(twice_area(r, 4) == 2 * (x2 - x1) * (y2 - y1));
        for (int q = 0; q < 50; q++) {
            P pt = {rnd(-25, 25), rnd(-25, 25)};
            int want = (pt.x > x1 && pt.x < x2 && pt.y > y1 && pt.y < y2) ? 1 : (pt.x >= x1 && pt.x <= x2 && pt.y >= y1 && pt.y <= y2) ? 2 : 0;
            assert(point_in_polygon(r, 4, pt) == want);
        }
    }
    P tri[3] = {{0, 0}, {4, 0}, {0, 3}};
    assert(twice_area(tri, 3) == 12);
    printf("geometry basics OK\n");
    return 0;
}
