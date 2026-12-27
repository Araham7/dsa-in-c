/* সমস্যা 21: Set-এ দুটি সবচেয়ে দূরের বিন্দু (diameter), O(n log n)-এ:
 *   1. convex hull (সবচেয়ে দূরের জোড়া সবসময় দুটি hull vertex)
 *   2. ROTATING CALIPERS: প্রতিটি hull edge-এর জন্য দ্বিতীয় pointer এগোও যতক্ষণ
 *      ত্রিভুজের area (edge থেকে দূরত্ব) বাড়ে; দূরের vertex
 *      শুধু সামনেই যায়, তাই পুরো loop O(h)।
 * Squared distance সব নির্ভুল রাখে। সব জোড়া O(n^2) দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

static int cmpP(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }
static int hull(P *pts, int n, P *h)
{
    qsort(pts, n, sizeof(P), cmpP);
    int k = 0;
    for (int i = 0; i < n; i++) { while (k >= 2 && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--; h[k++] = pts[i]; }
    for (int i = n - 2, lo = k + 1; i >= 0; i--) { while (k >= lo && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--; h[k++] = pts[i]; }
    return n > 1 ? k - 1 : k;
}

long long diameter2(P *pts, int n)
{
    P h[2 * 400 + 2];
    int k = hull(pts, n, h);
    if (k == 1) return 0;
    if (k == 2) return dist2(h[0], h[1]);
    long long best = 0;
    for (int i = 0, j = 1; i < k; i++) {
        P a = h[i], b = h[(i + 1) % k];
        while (cross(a, b, h[(j + 1) % k]) > cross(a, b, h[j])) j = (j + 1) % k;   /* edge ab থেকে আরও দূরে */
        long long d = dist2(a, h[j]); if (d > best) best = d;
        d = dist2(b, h[j]); if (d > best) best = d;
    }
    return best;
}

int main(void)
{
    P pts[400];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, it < 1900 ? 40 : 400), R = rnd(1, 1000);
        for (int i = 0; i < n; i++) pts[i] = (P){rnd(-R, R), rnd(-R, R)};
        long long want = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (dist2(pts[i], pts[j]) > want) want = dist2(pts[i], pts[j]);
        assert(diameter2(pts, n) == want);
    }
    printf("p21 OK\n");
    return 0;
}
