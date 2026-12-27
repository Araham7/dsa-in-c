/* Problem 25: Average O(n) mein k-th SABSE BADA element (quickselect), aur
 *             "top k elements" (sab, kisi bhi kram mein) by-product ki tarah:
 *             index n-k chunne ke baad, index >= n-k par sab usse >= hain.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

int select_kth(int *a, int n, int idx)       /* sorted index idx par value; a ko aanshik roop se kram deta hai */
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        swap(&a[lo + sc_rand(0, hi - lo)], &a[hi]);
        int p = a[hi], i = lo;
        for (int j = lo; j < hi; j++) if (a[j] < p) swap(&a[i++], &a[j]);
        swap(&a[i], &a[hi]);
        if (i == idx) return a[i];
        if (idx < i) hi = i - 1; else lo = i + 1;
    }
    return a[lo];
}

int kth_largest(int *a, int n, int k) { return select_kth(a, n, n - k); }

int main(void)
{
    int a[] = {3, 2, 1, 5, 6, 4};
    assert(kth_largest(a, 6, 2) == 5);
    int r[500], s[500];
    for (int t = 0; t < 400; t++) {
        int n = sc_rand(1, 500), k = 0;
        for (int i = 0; i < n; i++) s[i] = r[i] = sc_rand(0, 60);
        qsort(s, n, sizeof(int), sc_cmp);
        k = sc_rand(1, n);
        int v = kth_largest(r, n, k);
        assert(v == s[n - k]);
        for (int i = n - k; i < n; i++) assert(r[i] >= v);       /* top-k aakhir mein baithte hain */
        for (int i = 0; i < n - k; i++) assert(r[i] <= v);
    }
    printf("p25 OK\n");
    return 0;
}
