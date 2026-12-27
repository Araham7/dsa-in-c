/* সমস্যা 17: সব গাছের চারপাশে ক্ষুদ্রতম বেড়া: convex hull (monotone chain),
 *             তার দ্বিগুণ AREA (নির্ভুল integer) আর তার PERIMETER।
 * Brute-force hull দিয়ে যাচাই: directed pair (i, j) hull edge যদি
 * প্রতিটি অন্য বিন্দু i -> j-এর বাঁয়ে থাকে বা segment-এর ওপরেই
 * (O(n^3), আলাদা ভাবনা, একই ফল)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

static int cmpP(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

int hull(P *pts, int n, P *h)                          /* CCW, collinear বিন্দু নেই; size ফেরত দেয় */
{
    qsort(pts, n, sizeof(P), cmpP);
    int k = 0;
    for (int i = 0; i < n; i++) { while (k >= 2 && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--; h[k++] = pts[i]; }
    for (int i = n - 2, lo = k + 1; i >= 0; i--) { while (k >= lo && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--; h[k++] = pts[i]; }
    return n > 1 ? k - 1 : k;
}

long long area2(P *h, int k) { long long a = 0; for (int i = 0; i < k; i++) a += h[i].x * h[(i + 1) % k].y - h[(i + 1) % k].x * h[i].y; return a; }
double perimeter(P *h, int k) { double s = 0; if (k < 2) return 0; for (int i = 0; i < k; i++) s += sqrt((double)dist2(h[i], h[(i + 1) % k])); return s; }

int main(void)
{
    P pts[60], h[130];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 40), R = rnd(1, 10);
        for (int i = 0; i < n; i++) pts[i] = (P){rnd(-R, R), rnd(-R, R)};
        int k = hull(pts, n, h);
        /* brute force-এর জন্য duplicate বিন্দু সরাও */
        int m = 0;
        for (int i = 0; i < n; i++) if (!m || pts[i].x != pts[m - 1].x || pts[i].y != pts[m - 1].y) pts[m++] = pts[i];
        long long A = area2(h, k);
        double per = perimeter(h, k);
        /* brute force: hull edge গোনো আর তাদের দৈর্ঘ্য / signed area যোগ করো */
        int edges = 0;
        long long bA = 0;
        double bper = 0;
        for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) {
            if (i == j) continue;
            int ok = 1;
            for (int t = 0; t < m && ok; t++) {
                long long c = cross(pts[i], pts[j], pts[t]);
                if (c < 0 || (c == 0 && dot(pts[t], pts[i], pts[j]) > 0)) ok = 0;   /* ডান দিক, বা বাইরে collinear */
            }
            if (ok) { edges++; bA += pts[i].x * pts[j].y - pts[j].x * pts[i].y; bper += sqrt((double)dist2(pts[i], pts[j])); }
        }
        if (m >= 3 && A > 0) { assert(edges == k && bA == A && fabs(bper - per) < 1e-6); }
        else assert(A == 0);                           /* সব বিন্দু collinear (বা একটি বিন্দু) */
    }
    printf("p17 OK\n");
    return 0;
}
