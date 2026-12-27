/* उदाहरण 11: Plane में बिंदुओं का CLOSEST PAIR, O(n log n) में।
 *
 * Brute force सभी n^2/2 जोड़ियाँ जाँचता है। Divide and conquer:
 *   1. बिंदुओं को x से sort करें; बीच के x पर तोड़ें
 *   2. d = min(left पर closest pair, right पर closest pair)
 *   3. COMBINE: सिर्फ़ dividing line से d के अंदर के बिंदु ("strip")
 *      बेहतर कर सकते हैं। y से sorted, हर strip बिंदु को सिर्फ़ अगले कुछ
 *      बिंदुओं (अधिकतम 7) से compare करना है जिनका y d के अंदर हो - एक geometric packing तथ्य।
 * Halves को merge (merge sort जैसा) से y से sorted रखना O(n log n) देता है।
 * long long में squared distances - कोई floating point नहीं, कोई sqrt नहीं।
 * असल ज़िंदगी: air-traffic control (दो planes बहुत पास), games में collision
 * detection, GPS points की clustering।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long d2(P a, P b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }
static int by_x(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

static P *tmp;
/* p[lo..hi) entry पर x से sorted; exit पर y से sorted; best squared distance लौटाता है */
static long long rec(P *p, int lo, int hi)
{
    if (hi - lo <= 3) {                                /* छोटा: brute force, फिर y से sort */
        long long best = 1LL << 62;
        for (int i = lo; i < hi; i++) for (int j = i + 1; j < hi; j++) if (d2(p[i], p[j]) < best) best = d2(p[i], p[j]);
        for (int i = lo + 1; i < hi; i++) for (int j = i; j > lo && p[j].y < p[j - 1].y; j--) { P t = p[j]; p[j] = p[j - 1]; p[j - 1] = t; }
        return best;
    }
    int mid = (lo + hi) / 2;
    long long midx = p[mid].x;
    long long best = rec(p, lo, mid), r = rec(p, mid, hi);
    if (r < best) best = r;
    int i = lo, j = mid, k = lo;                       /* दोनों halves को y से merge करें */
    while (i < mid || j < hi) tmp[k++] = (j >= hi || (i < mid && p[i].y <= p[j].y)) ? p[i++] : p[j++];
    for (k = lo; k < hi; k++) p[k] = tmp[k];
    int m = 0;                                         /* strip, पहले से y क्रम में */
    for (k = lo; k < hi; k++) if ((p[k].x - midx) * (p[k].x - midx) < best) tmp[m++] = p[k];
    for (int a = 0; a < m; a++)
        for (int b = a + 1; b < m && (tmp[b].y - tmp[a].y) * (tmp[b].y - tmp[a].y) < best; b++)
            if (d2(tmp[a], tmp[b]) < best) best = d2(tmp[a], tmp[b]);
    return best;
}

long long closest_pair(P *p, int n)
{
    qsort(p, n, sizeof(P), by_x);
    tmp = malloc(n * sizeof(P));
    long long r = rec(p, 0, n);
    free(tmp);
    return r;
}

int main(void)
{
    static P pts[3000], copy[3000];
    for (int it = 0; it < 200; it++) {
        int n = rnd(2, 3000);
        for (int i = 0; i < n; i++) { pts[i].x = rnd(-100000, 100000); pts[i].y = rnd(-100000, 100000); copy[i] = pts[i]; }
        if (it % 5 == 0) for (int i = 0; i < n; i++) { pts[i].x = rnd(0, 30); copy[i] = pts[i]; }   /* कई बराबर x: split पर दबाव */
        long long want = 1LL << 62;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (d2(copy[i], copy[j]) < want) want = d2(copy[i], copy[j]);
        assert(closest_pair(pts, n) == want);
    }
    printf("closest pair OK\n");
    return 0;
}
