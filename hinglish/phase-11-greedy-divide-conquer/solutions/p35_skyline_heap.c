/* Problem 35: Skyline phir se (example 16 ne divide and conquer use kiya) - ab
 *             SWEEP LINE + MAX-HEAP ke saath, aur dono sahmat hone chahiye.
 * Har building edge par events, x se sorted. Har x par: yahan shuru hone wali buildings ko
 * max-heap mein jodo (key = height, plus building ka right edge), lazily
 * KHATAM ho chuki buildings pop karo (right <= x), aur current height = heap top
 * (ya 0). Jab bhi badle ek key point output karo.  O(n log n).
 * Do algorithms, ek jawab: dono ke liye ek mazboot test.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { int l, r, h; } B;
typedef struct { int x, h; } KP;
static int by_l(const void *a, const void *b) { return ((const B *)a)->l - ((const B *)b)->l; }
static int cmpi(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int skyline_heap(B *b, int n, KP *out)
{
    qsort(b, n, sizeof(B), by_l);
    int *xs = malloc((2 * n + 1) * sizeof(int)), nx = 0, k = 0, i = 0, prev = 0;
    for (int j = 0; j < n; j++) { xs[nx++] = b[j].l; xs[nx++] = b[j].r; }
    qsort(xs, nx, sizeof(int), cmpi);
    Heap h = {0};                                      /* max-heap: key = -(height * 2^20 + right) */
    for (int t = 0; t < nx; t++) {
        int x = xs[t];
        if (t && x == xs[t - 1]) continue;
        while (i < n && b[i].l == x) { heap_push(&h, -((long long)b[i].h * (1 << 20) + b[i].r)); i++; }
        while (h.n && (-heap_top(&h)) % (1 << 20) <= x) heap_pop(&h);   /* khatam buildings */
        int cur = h.n ? (int)((-heap_top(&h)) / (1 << 20)) : 0;
        if (cur != prev) { out[k].x = x; out[k].h = cur; k++; prev = cur; }
    }
    heap_free(&h); free(xs);
    return k;
}

/* divide and conquer version (example 16 jaisa) */
static int merge_sky(const KP *a, int na, const KP *c, int nc, KP *out)
{
    int i = 0, j = 0, k = 0, h1 = 0, h2 = 0;
    while (i < na || j < nc) {
        int x;
        if (j >= nc || (i < na && a[i].x < c[j].x)) { x = a[i].x; h1 = a[i++].h; }
        else if (i >= na || c[j].x < a[i].x) { x = c[j].x; h2 = c[j++].h; }
        else { x = a[i].x; h1 = a[i++].h; h2 = c[j++].h; }
        int h = h1 > h2 ? h1 : h2;
        if (k && out[k - 1].x == x) { out[k - 1].h = h; if (k > 1 && out[k - 2].h == h) k--; }
        else if (!k || out[k - 1].h != h) { out[k].x = x; out[k].h = h; k++; }
    }
    return k;
}
static int sky_dc(const B *b, int lo, int hi, KP *out)
{
    if (hi - lo == 0) return 0;
    if (hi - lo == 1) { out[0] = (KP){b[lo].l, b[lo].h}; out[1] = (KP){b[lo].r, 0}; return 2; }
    int mid = (lo + hi) / 2;
    KP *L = malloc(2 * (mid - lo) * sizeof(KP)), *R = malloc(2 * (hi - mid) * sizeof(KP));
    int k = merge_sky(L, sky_dc(b, lo, mid, L), R, sky_dc(b, mid, hi, R), out);
    free(L); free(R);
    return k;
}

int main(void)
{
    B b[300], c[300];
    KP o1[700], o2[700];
    for (int it = 0; it < 1000; it++) {
        int n = rnd(0, 200);
        for (int i = 0; i < n; i++) { b[i].l = rnd(0, 500); b[i].r = b[i].l + rnd(1, 60); b[i].h = rnd(1, 50); c[i] = b[i]; }
        int k1 = skyline_heap(b, n, o1), k2 = sky_dc(c, 0, n, o2);
        assert(k1 == k2);
        for (int i = 0; i < k1; i++) assert(o1[i].x == o2[i].x && o1[i].h == o2[i].h);
    }
    printf("p35 OK\n");
    return 0;
}
