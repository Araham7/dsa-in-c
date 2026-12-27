/*
 * 14_counting_sort.c
 * ------------------
 * Topic : Counting sort - NOT comparison based. For integer keys in a small
 *         range [min, max] (k = max - min + 1 values). O(n + k) time, O(n + k) space.
 *
 *   1. count[v] = how many times value v occurs
 *   2. prefix sums: count[v] = how many values are <= v  (= one past v's last slot)
 *   3. walk the input from the RIGHT, place each value at --count[v]
 *      (right-to-left keeps equal keys in their original order -> STABLE)
 *
 * Beats the O(n log n) lower bound because it never compares two elements.
 * Useless when the range k is huge (e.g. values up to 10^9).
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
    for (int i = 0; i < n; i++) count[a[i] - mn]++;              /* 1. count */
    for (int v = 1; v < k; v++) count[v] += count[v - 1];        /* 2. prefix sums */
    for (int i = n - 1; i >= 0; i--) out[--count[a[i] - mn]] = a[i];   /* 3. place (stable) */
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
