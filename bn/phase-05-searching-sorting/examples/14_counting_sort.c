/*
 * 14_counting_sort.c
 * ------------------
 * বিষয় : Counting sort - তুলনাভিত্তিক নয়। ছোট পরিসর [min, max]
 *         (k = max - min + 1টি মান)-এ পূর্ণসংখ্যা key-এর জন্য। O(n + k) সময়, O(n + k) জায়গা।
 *
 *   1. count[v] = মান v কতবার আসে
 *   2. prefix sums: count[v] = কতগুলো মান <= v  (= v-এর শেষ ঘরের এক পরে)
 *   3. ইনপুটে ডান থেকে চলো, প্রতিটি মান --count[v]-এ রাখো
 *      (ডান-থেকে-বাঁয়ে সমান key মূল ক্রমে রাখে -> STABLE)
 *
 * O(n log n) নিম্নসীমা হারায় কারণ কখনো দুটি উপাদান তুলনা করে না।
 * অকেজো যখন পরিসর k বিশাল (যেমন 10^9 পর্যন্ত মান)।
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
    for (int i = 0; i < n; i++) count[a[i] - mn]++;              /* 1. গোনো */
    for (int v = 1; v < k; v++) count[v] += count[v - 1];        /* 2. prefix sums */
    for (int i = n - 1; i >= 0; i--) out[--count[a[i] - mn]] = a[i];   /* 3. বসাও (stable) */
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
