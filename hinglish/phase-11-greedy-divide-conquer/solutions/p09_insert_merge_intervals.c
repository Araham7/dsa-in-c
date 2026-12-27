/* Problem 09: (a) Overlapping closed intervals merge karo.
 *             (b) Ek sorted, non-overlapping list mein naya interval INSERT karo aur merge karo
 *                 - O(n) mein dobara sort kiye bina: naye ke shuru hone se pehle khatam hone wale sab
 *                 copy karo, usse overlap karne wale sab nigal lo, baaki copy karo.
 * Iske khilaaf jaancha: insert = append + merge.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int s, e; } Iv;
static int by_start(const void *a, const void *b) { const Iv *x = a, *y = b; return x->s != y->s ? x->s - y->s : x->e - y->e; }

int merge(Iv *a, int n, Iv *out)
{
    qsort(a, n, sizeof(Iv), by_start);
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (k && a[i].s <= out[k - 1].e) { if (a[i].e > out[k - 1].e) out[k - 1].e = a[i].e; }
        else out[k++] = a[i];
    }
    return k;
}

int insert(const Iv *a, int n, Iv nw, Iv *out)
{
    int k = 0, i = 0;
    while (i < n && a[i].e < nw.s) out[k++] = a[i++];  /* poori tarah pehle */
    while (i < n && a[i].s <= nw.e) {                  /* overlap karte: nw badhao */
        if (a[i].s < nw.s) nw.s = a[i].s;
        if (a[i].e > nw.e) nw.e = a[i].e;
        i++;
    }
    out[k++] = nw;
    while (i < n) out[k++] = a[i++];                   /* poori tarah baad mein */
    return k;
}

int main(void)
{
    Iv a[] = {{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, out[16];
    int k = insert(a, 5, (Iv){4, 8}, out);
    assert(k == 3 && out[1].s == 3 && out[1].e == 10);
    Iv x[40], m[40], t[40], w[40];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 20);
        for (int i = 0; i < n; i++) { x[i].s = rnd(0, 50); x[i].e = x[i].s + rnd(0, 5); }
        int nm = merge(x, n, m);                       /* m: sorted, disjoint */
        for (int i = 1; i < nm; i++) assert(m[i].s > m[i - 1].e);
        Iv nw; nw.s = rnd(0, 55); nw.e = nw.s + rnd(0, 8);
        int a1 = insert(m, nm, nw, w);
        for (int i = 0; i < nm; i++) t[i] = m[i];
        t[nm] = nw;
        Iv ref[40];
        int a2 = merge(t, nm + 1, ref);
        assert(a1 == a2);
        for (int i = 0; i < a1; i++) assert(w[i].s == ref[i].s && w[i].e == ref[i].e);
    }
    printf("p09 OK\n");
    return 0;
}
