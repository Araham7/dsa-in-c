/* উদাহরণ 11: সমতলে বিন্দুর CLOSEST PAIR, O(n log n)-এ।
 *
 * Brute force সব n^2/2 জোড়া যাচাই করে। Divide and conquer:
 *   1. বিন্দু x অনুযায়ী sort করো; মাঝের x-এ ভাঙো
 *   2. d = min(left-এ closest pair, right-এ closest pair)
 *   3. COMBINE: শুধু বিভাজক রেখা থেকে d-এর মধ্যের বিন্দু ("strip")
 *      উন্নত করতে পারে। y অনুযায়ী sorted, প্রতিটি strip বিন্দুকে শুধু পরের কয়েকটি
 *      বিন্দুর (সর্বোচ্চ 7) সাথে তুলনা করতে হয় যাদের y d-এর মধ্যে - একটি জ্যামিতিক packing তথ্য।
 * অর্ধেকগুলো merge (merge sort-এর মতো) দিয়ে y অনুযায়ী sorted রাখলে O(n log n)।
 * long long-এ squared distance - floating point নেই, sqrt নেই।
 * বাস্তব জীবন: air-traffic control (দুটি বিমান খুব কাছে), game-এ collision
 * detection, GPS বিন্দুর clustering।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long d2(P a, P b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }
static int by_x(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

static P *tmp;
/* p[lo..hi) শুরুতে x অনুযায়ী sorted; শেষে y অনুযায়ী sorted; সেরা squared distance ফেরত দেয় */
static long long rec(P *p, int lo, int hi)
{
    if (hi - lo <= 3) {                                /* ছোট: brute force, তারপর y দিয়ে sort */
        long long best = 1LL << 62;
        for (int i = lo; i < hi; i++) for (int j = i + 1; j < hi; j++) if (d2(p[i], p[j]) < best) best = d2(p[i], p[j]);
        for (int i = lo + 1; i < hi; i++) for (int j = i; j > lo && p[j].y < p[j - 1].y; j--) { P t = p[j]; p[j] = p[j - 1]; p[j - 1] = t; }
        return best;
    }
    int mid = (lo + hi) / 2;
    long long midx = p[mid].x;
    long long best = rec(p, lo, mid), r = rec(p, mid, hi);
    if (r < best) best = r;
    int i = lo, j = mid, k = lo;                       /* দুই অর্ধেক y দিয়ে merge করো */
    while (i < mid || j < hi) tmp[k++] = (j >= hi || (i < mid && p[i].y <= p[j].y)) ? p[i++] : p[j++];
    for (k = lo; k < hi; k++) p[k] = tmp[k];
    int m = 0;                                         /* strip, আগেই y ক্রমে */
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
        if (it % 5 == 0) for (int i = 0; i < n; i++) { pts[i].x = rnd(0, 30); copy[i] = pts[i]; }   /* অনেক সমান x: split-এ চাপ */
        long long want = 1LL << 62;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (d2(copy[i], copy[j]) < want) want = d2(copy[i], copy[j]);
        assert(closest_pair(pts, n) == want);
    }
    printf("closest pair OK\n");
    return 0;
}
