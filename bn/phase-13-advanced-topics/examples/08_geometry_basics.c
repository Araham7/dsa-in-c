/* উদাহরণ 08: COMPUTATIONAL GEOMETRY মৌলিক - সব INTEGER দিয়ে (নির্ভুল, epsilon নেই)।
 *
 *   CROSS PRODUCT  cross(O, A, B) = (A - O) x (B - O) = (Ax-Ox)(By-Oy) - (Ay-Oy)(Bx-Ox)
 *     > 0: O -> A -> B বাঁয়ে ঘোরে (counter-clockwise), < 0: ডানে, 0: collinear।
 *     |cross| = ত্রিভুজ OAB-এর দ্বিগুণ area।
 *   SEGMENT INTERSECTION: segment AB আর CD ছেদ করে যদি C আর D AB-র আলাদা
 *     দিকে থাকে আর A আর B CD-র আলাদা দিকে থাকে (সাথে collinear বিশেষ ক্ষেত্র)।
 *   POLYGON AREA (shoelace): 2 * area = | edge-গুলোর ওপর x_i y_{i+1} - x_{i+1} y_i-এর যোগফল |
 *   POINT IN POLYGON: ডানের ray-র crossing গোনো (বিজোড় = ভেতরে)।
 * বাস্তব জীবন: GIS / map (এই GPS বিন্দু কি শহরের সীমানার ভেতরে?), CAD, game,
 * robot path planning, PCB design-rule যাচাই (দুটি trace কি ছেদ করে?)।
 * যাচাই: intersection brute-force rational parametric test দিয়ে; point in
 * polygon আয়তক্ষেত্রে (স্পষ্ট সত্য); area আয়তক্ষেত্র আর ত্রিভুজে।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
long long cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static int sgn(long long v) { return (v > 0) - (v < 0); }
static int on_segment(P a, P b, P p)                   /* p ab-র সাথে collinear: মাঝে আছে কি? */
{
    return (p.x >= (a.x < b.x ? a.x : b.x)) && (p.x <= (a.x > b.x ? a.x : b.x)) && (p.y >= (a.y < b.y ? a.y : b.y)) && (p.y <= (a.y > b.y ? a.y : b.y));
}

int segments_intersect(P a, P b, P c, P d)             /* স্পর্শও ছেদ ধরা হয় */
{
    int d1 = sgn(cross(a, b, c)), d2 = sgn(cross(a, b, d)), d3 = sgn(cross(c, d, a)), d4 = sgn(cross(c, d, b));
    if (d1 * d2 < 0 && d3 * d4 < 0) return 1;          /* proper crossing */
    if (d1 == 0 && on_segment(a, b, c)) return 1;      /* একটি endpoint অন্য segment-এ আছে */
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

int point_in_polygon(const P *p, int n, P q)           /* 1 ভেতরে, 0 বাইরে, 2 সীমানায় */
{
    int inside = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (cross(p[j], p[i], q) == 0 && on_segment(p[j], p[i], q)) return 2;
        if ((p[i].y > q.y) != (p[j].y > q.y)) {        /* edge q দিয়ে যাওয়া horizontal রেখার দুই দিকে */
            /* crossing-এর x > q.x ?  ভাগ ছাড়া তুলনা: চিহ্ন edge-এর দিকের ওপর নির্ভর করে */
            long long lhs = (q.x - p[i].x) * (p[j].y - p[i].y), rhs = (p[j].x - p[i].x) * (q.y - p[i].y);
            if (p[j].y > p[i].y ? lhs < rhs : lhs > rhs) inside ^= 1;
        }
    }
    return inside;
}

/* brute: segment a + t(b - a), c + u(d - c), 0 <= t, u <= 1 হিসেবে, নির্ভুল ভগ্নাংশে সমাধান; সাথে collinear overlap */
static int brute_intersect(P a, P b, P c, P d)
{
    long long rx = b.x - a.x, ry = b.y - a.y, sx = d.x - c.x, sy = d.y - c.y;
    long long den = rx * sy - ry * sx, qpx = c.x - a.x, qpy = c.y - a.y;
    if (den == 0) {                                    /* parallel: শুধু collinear আর overlapping হলে ছেদ */
        if (qpx * ry - qpy * rx != 0) return 0;
        /* collinear: রেখায় 1-D interval [lo1, hi1], [lo2, hi2] হিসেবে project করে overlap test করো */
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
        if (p[0].x == p[1].x && p[0].y == p[1].y) continue;   /* brute force-এর জন্য degenerate segment বাদ দাও */
        if (p[2].x == p[3].x && p[2].y == p[3].y) continue;
        assert(segments_intersect(p[0], p[1], p[2], p[3]) == brute_intersect(p[0], p[1], p[2], p[3]));
    }
    for (int it = 0; it < 2000; it++) {                /* axis-aligned আয়তক্ষেত্র: সত্য সহজ */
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
