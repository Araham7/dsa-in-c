/* Example 11: Plane mein points ka CLOSEST PAIR, O(n log n) mein.
 *
 * Brute force saari n^2/2 jodiyan check karta hai. Divide and conquer:
 *   1. points ko x se sort karo; beech ke x par todo
 *   2. d = min(left par closest pair, right par closest pair)
 *   3. COMBINE: sirf dividing line se d ke andar ke points ("strip")
 *      behtar kar sakte hain. y se sorted, har strip point ko sirf agle kuch
 *      points (zyada se zyada 7) se compare karna hai jinka y d ke andar ho - ek geometric packing tathya.
 * Halves ko merge (merge sort jaisa) se y se sorted rakhna O(n log n) deta hai.
 * long long mein squared distances - koi floating point nahi, koi sqrt nahi.
 * Asli zindagi: air-traffic control (do planes bahut paas), games mein collision
 * detection, GPS points ki clustering.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long d2(P a, P b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }
static int by_x(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

static P *tmp;
/* p[lo..hi) entry par x se sorted; exit par y se sorted; best squared distance return karta hai */
static long long rec(P *p, int lo, int hi)
{
    if (hi - lo <= 3) {                                /* chhota: brute force, phir y se sort */
        long long best = 1LL << 62;
        for (int i = lo; i < hi; i++) for (int j = i + 1; j < hi; j++) if (d2(p[i], p[j]) < best) best = d2(p[i], p[j]);
        for (int i = lo + 1; i < hi; i++) for (int j = i; j > lo && p[j].y < p[j - 1].y; j--) { P t = p[j]; p[j] = p[j - 1]; p[j - 1] = t; }
        return best;
    }
    int mid = (lo + hi) / 2;
    long long midx = p[mid].x;
    long long best = rec(p, lo, mid), r = rec(p, mid, hi);
    if (r < best) best = r;
    int i = lo, j = mid, k = lo;                       /* dono halves ko y se merge karo */
    while (i < mid || j < hi) tmp[k++] = (j >= hi || (i < mid && p[i].y <= p[j].y)) ? p[i++] : p[j++];
    for (k = lo; k < hi; k++) p[k] = tmp[k];
    int m = 0;                                         /* strip, pehle se y kram mein */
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
        if (it % 5 == 0) for (int i = 0; i < n; i++) { pts[i].x = rnd(0, 30); copy[i] = pts[i]; }   /* kai barabar x: split par dabaav */
        long long want = 1LL << 62;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (d2(copy[i], copy[j]) < want) want = d2(copy[i], copy[j]);
        assert(closest_pair(pts, n) == want);
    }
    printf("closest pair OK\n");
    return 0;
}
