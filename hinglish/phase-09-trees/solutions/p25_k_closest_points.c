/* Problem 25: Origin ke sabse paas k points.
 *   (a) squared distance se keyed size k ka MAX-heap: agar naya point rakhe gaye sabse
 *       door wale se paas hai, use badlo.  O(n log k).  (sqrt ki zaroorat nahi: x^2+y^2 compare karo)
 *   (b) distances par QUICKSELECT (Phase 5): average O(n).
 * Barabari exact SET ko ambiguous banati hai, isliye check sorted distances compare karta hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

int k_closest_heap(int (*p)[2], int n, int k, long long *dist_out)   /* k distances likhta hai */
{
    Heap h = {0};
    for (int i = 0; i < n; i++) {
        long long d = (long long)p[i][0] * p[i][0] + (long long)p[i][1] * p[i][1];
        long long key = -(d * 4096 + i);               /* distance se max-heap; index andar pack */
        if (h.n < k) heap_push(&h, key);
        else if (d < (-heap_top(&h)) / 4096) { heap_pop(&h); heap_push(&h, key); }
    }
    int m = 0;
    while (h.n) dist_out[m++] = (-heap_pop(&h)) / 4096;
    heap_free(&h);
    return m;
}

static void swapll(long long *a, long long *b) { long long t = *a; *a = *b; *b = t; }
void k_smallest_select(long long *d, int n, int k)    /* baad mein d[0..k-1] k sabse chhote hain */
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        long long pivot = d[lo + rnd(0, hi - lo)];
        int i = lo, j = hi;
        while (i <= j) { while (d[i] < pivot) i++; while (d[j] > pivot) j--; if (i <= j) swapll(&d[i++], &d[j--]); }
        if (k - 1 <= j) hi = j; else if (k - 1 >= i) lo = i; else break;
    }
}

static int cmpll(const void *a, const void *b) { long long x = *(const long long *)a, y = *(const long long *)b; return (x > y) - (x < y); }

int main(void)
{
    static int p[4000][2];
    static long long all[4000], h[4000], q[4000];
    for (int it = 0; it < 100; it++) {
        int n = rnd(1, 4000), k = rnd(1, n);
        for (int i = 0; i < n; i++) { p[i][0] = rnd(-300, 300); p[i][1] = rnd(-300, 300); all[i] = q[i] = (long long)p[i][0] * p[i][0] + (long long)p[i][1] * p[i][1]; }
        qsort(all, n, sizeof(long long), cmpll);
        assert(k_closest_heap(p, n, k, h) == k);
        qsort(h, k, sizeof(long long), cmpll);
        k_smallest_select(q, n, k);
        qsort(q, k, sizeof(long long), cmpll);
        for (int i = 0; i < k; i++) assert(h[i] == all[i] && q[i] == all[i]);
    }
    printf("p25 OK\n");
    return 0;
}
