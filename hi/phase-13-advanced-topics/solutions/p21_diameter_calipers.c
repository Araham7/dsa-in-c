/* प्रश्न 21: Set में दो सबसे दूर बिंदु (diameter), O(n log n) में:
 *   1. convex hull (सबसे दूर जोड़ी हमेशा दो hull vertices होती है)
 *   2. ROTATING CALIPERS: हर hull edge के लिए, दूसरे pointer को आगे बढ़ाएँ जब तक
 *      triangle area (edge से दूरी) बढ़ता रहे; दूर वाला vertex
 *      सिर्फ़ आगे ही बढ़ता है, इसलिए पूरा loop O(h) है।
 * Squared distances सब कुछ सटीक रखते हैं। सभी जोड़ियों O(n^2) से जाँचा गया।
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
        while (cross(a, b, h[(j + 1) % k]) > cross(a, b, h[j])) j = (j + 1) % k;   /* edge ab से ज़्यादा दूर */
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
