/*
 * 16_bucket_sort.c
 * ----------------
 * বিষয় : পরিসরে প্রায় সমভাবে ছড়ানো মানের জন্য bucket sort।
 *
 *   1. [0, 1) ঢাকা n-টি bucket বানাও
 *   2. মান v-কে bucket floor(v * n)-এ রাখো
 *   3. প্রতিটি (ছোট) bucket insertion sort দিয়ে সাজাও
 *   4. bucket-গুলো জুড়ে দাও
 * সমবণ্টিত ডেটায় প্রত্যাশিত O(n) (প্রতি bucket-এ ~1টি উপাদান)।
 * সব এক bucket-এ পড়লে সবচেয়ে খারাপ O(n^2)।
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void bucket_sort(double *a, int n)
{
    if (n < 2) return;
    int *count = calloc(n, sizeof *count), *start = malloc((n + 1) * sizeof *start);
    double *out = malloc(n * sizeof *out);
    if (!count || !start || !out) { free(count); free(start); free(out); return; }
    for (int i = 0; i < n; i++) count[(int)(a[i] * n)]++;          /* bucket আকার */
    start[0] = 0;
    for (int b = 0; b < n; b++) start[b + 1] = start[b] + count[b];
    int *fill = calloc(n, sizeof *fill);
    if (!fill) { free(count); free(start); free(out); return; }
    for (int i = 0; i < n; i++) { int b = (int)(a[i] * n); out[start[b] + fill[b]++] = a[i]; }
    for (int b = 0; b < n; b++)                                      /* প্রতিটি bucket-এ insertion sort */
        for (int i = start[b] + 1; i < start[b + 1]; i++) {
            double key = out[i];
            int j = i - 1;
            while (j >= start[b] && out[j] > key) { out[j + 1] = out[j]; j--; }
            out[j + 1] = key;
        }
    for (int i = 0; i < n; i++) a[i] = out[i];
    free(count); free(start); free(out); free(fill);
}

int main(void)
{
    double demo[] = {0.42, 0.32, 0.23, 0.52, 0.25, 0.47, 0.51};
    bucket_sort(demo, 7);
    for (int i = 0; i < 7; i++) printf("%.2f ", demo[i]);
    printf("\n");
    unsigned s = 99;
    for (int t = 0; t < 100; t++) {
        int n = 1 + t * 37;
        double *a = malloc(n * sizeof *a);
        if (!a) return 1;
        for (int i = 0; i < n; i++) { s = s * 1664525u + 1013904223u; a[i] = (s >> 8) / 16777216.0; }  /* [0,1) */
        bucket_sort(a, n);
        for (int i = 1; i < n; i++) assert(a[i - 1] <= a[i]);
        free(a);
    }
    return 0;
}
