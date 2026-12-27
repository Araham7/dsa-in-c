/* উদাহরণ 09: তিনটি জিনিস যার জন্য heap নিখুঁত।
 *   (a) আকার-k MIN-heap দিয়ে STREAM-এর k-টি বৃহত্তম: root হলো k-তম বৃহত্তম;
 *       root-এর চেয়ে বড় নতুন বস্তু তার জায়গা নেয়।  O(n log k), O(k) মেমরি।
 *   (b) k-টি sorted অ্যারে merge করো: (value, array id, index)-এর heap - সবসময়
 *       ক্ষুদ্রতম সামনের উপাদান pop করো।  O(N log k)।  (External sorting file এভাবেই merge করে।)
 *   (c) running median: নিচের অর্ধেকের জন্য MAX-heap, ওপরের অর্ধেকের জন্য MIN-heap,
 *       আকারের পার্থক্য সর্বোচ্চ 1।  Top থেকে median O(1)-এ; add O(log n)-এ।
 * প্রতিটি brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* long long key-এর একটি ছোট যথেষ্ট-generic min-heap (বাড়তি ডেটা key-তে encode করো) */
typedef struct { long long a[100000]; int n; } MinH;
static void mh_push(MinH *h, long long x)
{
    int i = h->n++;
    h->a[i] = x;
    while (i && h->a[(i - 1) / 2] > h->a[i]) { long long t = h->a[i]; h->a[i] = h->a[(i - 1) / 2]; h->a[(i - 1) / 2] = t; i = (i - 1) / 2; }
}
static long long mh_pop(MinH *h)
{
    long long top = h->a[0];
    h->a[0] = h->a[--h->n];
    for (int i = 0;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < h->n && h->a[l] < h->a[m]) m = l;
        if (r < h->n && h->a[r] < h->a[m]) m = r;
        if (m == i) break;
        long long t = h->a[i]; h->a[i] = h->a[m]; h->a[m] = t; i = m;
    }
    return top;
}

static int cmp(const void *x, const void *y) { return (*(const int *)x > *(const int *)y) - (*(const int *)x < *(const int *)y); }

int main(void)
{
    static MinH h, lo_max, hi_min;                     /* lo_max NEGATED মান রাখে = একটি max-heap */

    /* (a) stream-এর k-তম বৃহত্তম */
    int s[5000];
    for (int it = 0; it < 50; it++) {
        int n = rnd(1, 5000), k = rnd(1, 50);
        h.n = 0;
        for (int i = 0; i < n; i++) {
            s[i] = rnd(-10000, 10000);
            if (h.n < k) mh_push(&h, s[i]);
            else if (s[i] > h.a[0]) { mh_pop(&h); mh_push(&h, s[i]); }
        }
        qsort(s, n, sizeof(int), cmp);
        if (n >= k) assert(h.a[0] == s[n - k]);
    }

    /* (b) k-টি sorted অ্যারে merge করো। key = value * 2^20 + array_id * 2^10 + index, মান ছোট & অ-ঋণাত্মক */
    int arr[8][1000], len[8], out[8000], all[8000], total = 0;
    int k = 8;
    for (int a = 0; a < k; a++) {
        len[a] = rnd(0, 1000);
        for (int i = 0; i < len[a]; i++) all[total++] = arr[a][i] = rnd(0, 5000);
        qsort(arr[a], len[a], sizeof(int), cmp);
    }
    h.n = 0;
    for (int a = 0; a < k; a++) if (len[a]) mh_push(&h, ((long long)arr[a][0] << 20) | ((long long)a << 10) | 0);
    int m = 0;
    while (h.n) {
        long long x = mh_pop(&h);
        int a = (int)(x >> 10 & 1023), i = (int)(x & 1023);
        out[m++] = arr[a][i];
        if (i + 1 < len[a]) mh_push(&h, ((long long)arr[a][i + 1] << 20) | ((long long)a << 10) | (i + 1));
    }
    qsort(all, total, sizeof(int), cmp);
    assert(m == total);
    for (int i = 0; i < m; i++) assert(out[i] == all[i]);

    /* (c) running median (integer-এ থাকতে 2*median হিসেবে) */
    int seen[3000];
    for (int i = 0; i < 3000; i++) {
        int x = rnd(-1000, 1000);
        seen[i] = x;
        if (lo_max.n == 0 || x <= -lo_max.a[0]) mh_push(&lo_max, -x); else mh_push(&hi_min, x);
        if (lo_max.n > hi_min.n + 1) mh_push(&hi_min, -mh_pop(&lo_max));      /* আকার rebalance করো */
        else if (hi_min.n > lo_max.n) mh_push(&lo_max, -mh_pop(&hi_min));
        long long twice = lo_max.n > hi_min.n ? -2 * lo_max.a[0] : -lo_max.a[0] + hi_min.a[0];
        if (i % 97 == 0) {
            int c[3000];
            for (int j = 0; j <= i; j++) c[j] = seen[j];
            qsort(c, i + 1, sizeof(int), cmp);
            long long want = (i + 1) % 2 ? 2LL * c[i / 2] : (long long)c[i / 2] + c[i / 2 + 1];
            assert(twice == want);
        }
    }
    printf("k-th largest, k-way merge and running median OK\n");
    return 0;
}
