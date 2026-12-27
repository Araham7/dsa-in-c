/*
 * 18_sort_benchmark.c
 * -------------------
 * Topic : Same random data par sorts ke maape gaye running times.
 * Asli seconds mein O(n^2) vs O(n log n) vs O(n) ka antar dikhata hai.
 * Chhote sizes ke liye QUICK=1 se chalao. Asli numbers ke liye -O2 se compile karo.
 */

#include <stdio.h>
#include <time.h>
#include <assert.h>
#include "sort_check.h"

static void insertion(int *a, int n) { for (int i = 1; i < n; i++) { int k = a[i], j = i - 1; while (j >= 0 && a[j] > k) { a[j + 1] = a[j]; j--; } a[j + 1] = k; } }
static void msort(int *a, int lo, int hi, int *t)
{
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    msort(a, lo, mid, t); msort(a, mid + 1, hi, t);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) t[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i <= mid) t[k++] = a[i++];
    while (j <= hi) t[k++] = a[j++];
    memcpy(a + lo, t + lo, (hi - lo + 1) * sizeof *a);
}
static void merge_sort(int *a, int n) { int *t = malloc(n * sizeof *t); if (t) { msort(a, 0, n - 1, t); free(t); } }
static void qsort_wrap(int *a, int n) { qsort(a, n, sizeof *a, sc_cmp); }
static void counting(int *a, int n)
{
    int *c = calloc(1000001, sizeof *c);
    if (!c) return;
    for (int i = 0; i < n; i++) c[a[i]]++;
    for (int v = 0, k = 0; v <= 1000000; v++) while (c[v]--) a[k++] = v;
    free(c);
}

typedef void (*Fn)(int *, int);

int main(void)
{
    int quick = getenv("QUICK") != NULL;
    int sizes[] = {1000, 10000, 100000};
    const char *names[] = {"insertion O(n^2)", "merge O(n log n)", "qsort (library)", "counting O(n+k)"};
    Fn fns[] = {insertion, merge_sort, qsort_wrap, counting};
    printf("%-18s %10s %10s %10s\n", "algorithm", "n=1e3", "n=1e4", "n=1e5");
    for (int f = 0; f < 4; f++) {
        printf("%-18s", names[f]);
        for (int s = 0; s < 3; s++) {
            int n = sizes[s];
            if (quick && n > 10000) { printf(" %10s", "-"); continue; }
            if (f == 0 && n > 10000 && !quick) { printf(" %10s", "(skipped)"); continue; }
            int *a = malloc(n * sizeof *a), *orig = malloc(n * sizeof *orig);
            if (!a || !orig) return 1;
            for (int i = 0; i < n; i++) orig[i] = a[i] = sc_rand(0, 1000000);
            clock_t t0 = clock();
            fns[f](a, n);
            double sec = (double)(clock() - t0) / CLOCKS_PER_SEC;
            assert(sc_same_as_qsort(orig, a, n));
            printf(" %9.4fs", sec);
            free(a); free(orig);
        }
        printf("\n");
    }
    return 0;
}
