/* Problem 19: For a lattice polygon (integer vertices), find
 *     B = lattice points on the boundary  (sum of gcd(|dx|, |dy|) over edges)
 *     I = lattice points strictly inside   (Pick: A = I + B/2 - 1  =>  I = (2A - B + 2) / 2)
 * where 2A comes from the shoelace formula. No point-by-point counting needed.
 * Checked by actually testing every lattice point in the bounding box
 * (convex polygons from p17's hull, so the inside test is simple).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

void pick(P *v, int n, long long *B, long long *I)
{
    long long A2 = 0;
    *B = 0;
    for (int i = 0; i < n; i++) {
        P a = v[i], b = v[(i + 1) % n];
        A2 += a.x * b.y - b.x * a.y;
        *B += gcdll(b.x - a.x, b.y - a.y);
    }
    if (A2 < 0) A2 = -A2;
    *I = (A2 - *B + 2) / 2;
}

static int cmpP(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }
static int hull(P *pts, int n, P *h)
{
    qsort(pts, n, sizeof(P), cmpP);
    int k = 0;
    for (int i = 0; i < n; i++) { while (k >= 2 && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--; h[k++] = pts[i]; }
    for (int i = n - 2, lo = k + 1; i >= 0; i--) { while (k >= lo && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--; h[k++] = pts[i]; }
    return k - 1;
}

int main(void)
{
    P sq[] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    long long B, I;
    pick(sq, 4, &B, &I);
    assert(B == 16 && I == 9);
    P pts[30], h[70];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(3, 25), R = rnd(2, 15);
        for (int i = 0; i < n; i++) pts[i] = (P){rnd(-R, R), rnd(-R, R)};
        int k = hull(pts, n, h);
        if (k < 3) continue;
        pick(h, k, &B, &I);
        long long b = 0, in = 0;
        for (long long x = -R; x <= R; x++) for (long long y = -R; y <= R; y++) {
            P p = {x, y};
            int inside = 1, on = 0;
            for (int i = 0; i < k; i++) {
                long long c = cross(h[i], h[(i + 1) % k], p);
                if (c < 0) inside = 0;
                if (c == 0 && dot(p, h[i], h[(i + 1) % k]) <= 0) on = 1;
            }
            if (on) b++; else if (inside) in++;
        }
        assert(b == B && in == I);
    }
    printf("p19 OK\n");
    return 0;
}
