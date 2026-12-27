/*
 * 14_counting_sort.c
 * ------------------
 * विषय : Counting sort - तुलना पर आधारित नहीं। छोटी रेंज [min, max]
 *         (k = max - min + 1 मान) में पूर्णांक keys के लिए। O(n + k) समय, O(n + k) स्थान।
 *
 *   1. count[v] = मान v कितनी बार आता है
 *   2. prefix sums: count[v] = कितने मान <= v हैं  (= v की आख़िरी जगह से एक आगे)
 *   3. इनपुट पर दाएँ से चलें, हर मान को --count[v] पर रखें
 *      (दाएँ-से-बाएँ बराबर keys को उनके मूल क्रम में रखता है -> STABLE)
 *
 * O(n log n) निचली सीमा को हराता है क्योंकि यह कभी दो तत्वों की तुलना नहीं करता।
 * बेकार जब रेंज k बहुत बड़ी हो (जैसे 10^9 तक मान)।
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

void counting_sort(int *a, int n)
{
    if (n < 2) return;
    int mn = a[0], mx = a[0];
    for (int i = 1; i < n; i++) { if (a[i] < mn) mn = a[i]; if (a[i] > mx) mx = a[i]; }
    int k = mx - mn + 1;
    int *count = calloc(k, sizeof *count), *out = malloc(n * sizeof *out);
    if (!count || !out) { free(count); free(out); return; }
    for (int i = 0; i < n; i++) count[a[i] - mn]++;              /* 1. गिनें */
    for (int v = 1; v < k; v++) count[v] += count[v - 1];        /* 2. prefix sums */
    for (int i = n - 1; i >= 0; i--) out[--count[a[i] - mn]] = a[i];   /* 3. रखें (stable) */
    memcpy(a, out, n * sizeof *a);
    free(count); free(out);
}

int main(void)
{
    int demo[] = {4, 2, 2, 8, 3, 3, 1};
    counting_sort(demo, 7);
    for (int i = 0; i < 7; i++) printf("%d ", demo[i]);
    printf("\n");
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 3000), a[3000], b[3000];
        for (int i = 0; i < n; i++) a[i] = b[i] = sc_rand(-100, 100);
        counting_sort(b, n);
        assert(sc_same_as_qsort(a, b, n));
    }
    return 0;
}
