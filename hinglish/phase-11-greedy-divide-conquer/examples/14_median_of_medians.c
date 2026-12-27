/* Example 14: WORST-CASE O(n) mein k-th smallest: MEDIAN OF MEDIANS.
 *
 * Quickselect (Phase 5) average par O(n) hai par badkismat pivots ke saath O(n^2).
 * Achhe pivot ki guarantee do:
 *   1. 5 ke groups mein todo, har group ka median dhoondho (5 items sort karo)
 *   2. un n/5 medians ka median RECURSIVELY dhoondho -> pivot
 *   3. uske aas-paas partition karo (three-way: <, ==, >) aur EK taraf recurse karo
 * Pivot ke har taraf kam se kam ~30% elements hone ki guarantee hai, isliye
 *   T(n) <= T(n/5) + T(7n/10) + O(n)  ->  O(n)   (kyunki 1/5 + 7/10 < 1)
 * Asli zindagi: seedhe kam use hota hai (constant factor bada hai), par yeh saboot hai
 * ki selection linear hai, aur C++ ka nth_element isi jaise idea par laut-ta hai.
 * Sorting se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static void isort(int *a, int n) { for (int i = 1; i < n; i++) for (int j = i; j > 0 && a[j] < a[j - 1]; j--) { int t = a[j]; a[j] = a[j - 1]; a[j - 1] = t; } }

int select_k(int *a, int n, int k)                     /* k 0-based hai; a ka kram badla jaata hai */
{
    for (;;) {
        if (n <= 10) { isort(a, n); return a[k]; }
        int g = (n + 4) / 5, *med = malloc(g * sizeof(int));
        for (int i = 0; i < g; i++) {
            int lo = 5 * i, len = n - lo < 5 ? n - lo : 5;
            isort(a + lo, len);
            med[i] = a[lo + len / 2];
        }
        int pivot = select_k(med, g, g / 2);           /* median of medians */
        free(med);
        int lt = 0, gt = 0;                            /* temporary buffer mein three-way partition */
        int *buf = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) if (a[i] < pivot) buf[lt++] = a[i];
        int eq_start = lt;
        for (int i = 0; i < n; i++) if (a[i] == pivot) buf[lt++] = a[i];
        int gt_start = lt;
        for (int i = 0; i < n; i++) if (a[i] > pivot) { buf[gt_start + gt] = a[i]; gt++; }
        memcpy(a, buf, n * sizeof(int));
        free(buf);
        if (k < eq_start) n = eq_start;                /* jawab "<" hisse mein */
        else if (k < gt_start) return pivot;           /* yahi pivot HAI */
        else { a += gt_start; k -= gt_start; n = gt; } /* jawab ">" hisse mein */
    }
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    static int a[20000], b[20000], c[20000];
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 20000);
        for (int i = 0; i < n; i++) a[i] = b[i] = rnd(0, 2) ? rnd(-100, 100) : rnd(-1000000, 1000000);
        if (it % 10 == 0) for (int i = 0; i < n; i++) a[i] = b[i] = i;          /* sorted input: koi samasya nahi */
        qsort(b, n, sizeof(int), cmp);
        for (int q = 0; q < 5; q++) {
            int k = rnd(0, n - 1);
            memcpy(c, a, n * sizeof(int));
            assert(select_k(c, n, k) == b[k]);
        }
    }
    printf("median of medians OK\n");
    return 0;
}
