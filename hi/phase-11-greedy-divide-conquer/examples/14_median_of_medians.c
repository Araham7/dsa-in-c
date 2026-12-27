/* उदाहरण 14: WORST-CASE O(n) में k-वाँ सबसे छोटा: MEDIAN OF MEDIANS।
 *
 * Quickselect (Phase 5) औसतन O(n) है पर बदक़िस्मत pivots के साथ O(n^2)।
 * अच्छे pivot की गारंटी दें:
 *   1. 5 के groups में तोड़ें, हर group का median खोजें (5 वस्तुएँ sort करें)
 *   2. उन n/5 medians का median RECURSIVELY खोजें -> pivot
 *   3. उसके आस-पास partition करें (three-way: <, ==, >) और एक ओर recurse करें
 * Pivot के हर ओर कम से कम ~30% तत्व होने की गारंटी है, इसलिए
 *   T(n) <= T(n/5) + T(7n/10) + O(n)  ->  O(n)   (क्योंकि 1/5 + 7/10 < 1)
 * असल ज़िंदगी: सीधे कम इस्तेमाल होता है (constant factor बड़ा है), पर यह सबूत है
 * कि selection linear है, और C++ का nth_element इसी जैसे विचार पर लौटता है।
 * Sorting से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static void isort(int *a, int n) { for (int i = 1; i < n; i++) for (int j = i; j > 0 && a[j] < a[j - 1]; j--) { int t = a[j]; a[j] = a[j - 1]; a[j - 1] = t; } }

int select_k(int *a, int n, int k)                     /* k 0-based है; a का क्रम बदला जाता है */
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
        int lt = 0, gt = 0;                            /* temporary buffer में three-way partition */
        int *buf = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) if (a[i] < pivot) buf[lt++] = a[i];
        int eq_start = lt;
        for (int i = 0; i < n; i++) if (a[i] == pivot) buf[lt++] = a[i];
        int gt_start = lt;
        for (int i = 0; i < n; i++) if (a[i] > pivot) { buf[gt_start + gt] = a[i]; gt++; }
        memcpy(a, buf, n * sizeof(int));
        free(buf);
        if (k < eq_start) n = eq_start;                /* उत्तर "<" हिस्से में */
        else if (k < gt_start) return pivot;           /* यही pivot है */
        else { a += gt_start; k -= gt_start; n = gt; } /* उत्तर ">" हिस्से में */
    }
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    static int a[20000], b[20000], c[20000];
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 20000);
        for (int i = 0; i < n; i++) a[i] = b[i] = rnd(0, 2) ? rnd(-100, 100) : rnd(-1000000, 1000000);
        if (it % 10 == 0) for (int i = 0; i < n; i++) a[i] = b[i] = i;          /* sorted input: कोई समस्या नहीं */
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
