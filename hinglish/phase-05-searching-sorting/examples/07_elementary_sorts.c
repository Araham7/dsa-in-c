/*
 * 07_elementary_sorts.c
 * ---------------------
 * Topic : Teen O(n^2) sorts, comparison aur swap counters ke saath.
 *
 * BUBBLE SORT    : paas ke galat-kram jodon ko baar-baar swap karo; pass k ke baad
 *                  k sabse bade jagah par hain. Kisi pass mein swap na ho to jaldi ruko.
 * SELECTION SORT : unsorted hisse ka minimum dhoondho, use aage swap karo.
 *                  Hamesha n(n-1)/2 comparisons, par zyada se zyada n-1 swaps.
 * INSERTION SORT : agla element lo aur use sorted hisse mein left khiskao
 *                  (haath mein taash sort karne jaisa). Lagbhag sorted ho to O(n).
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long cmps, swaps;
static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; swaps++; }

void bubble_sort(int *a, int n)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - pass; j++) {     /* aakhri 'pass' items pehle se jagah par */
            cmps++;
            if (a[j] > a[j + 1]) { swap(&a[j], &a[j + 1]); swapped = 1; }
        }
        if (!swapped) break;                          /* pehle se sorted: jaldi ruko */
    }
}

void selection_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) { cmps++; if (a[j] < a[min]) min = j; }
        if (min != i) swap(&a[i], &a[min]);
    }
}

void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            cmps++;
            if (a[j] <= key) break;          /* <= barabar elements ko kram mein rakhta hai (stable) */
            a[j + 1] = a[j];                 /* right khiskao (ek "move", swap gina jaata hai) */
            swaps++;
            j--;
        }
        a[j + 1] = key;
    }
}

typedef void (*SortFn)(int *, int);

void report(const char *name, SortFn f, const int *src, int n)
{
    int a[1000];
    memcpy(a, src, n * sizeof(int));
    cmps = swaps = 0;
    f(a, n);
    assert(sc_same_as_qsort(src, a, n));
    printf("  %-10s comparisons=%7lld  swaps/moves=%7lld\n", name, cmps, swaps);
}

int main(void)
{
    int n = 1000, randm[1000], sorted[1000], rev[1000];
    for (int i = 0; i < n; i++) { randm[i] = sc_rand(0, 9999); sorted[i] = i; rev[i] = n - i; }
    const char *labels[] = {"random", "already sorted", "reverse sorted"};
    int *inputs[] = {randm, sorted, rev};
    for (int k = 0; k < 3; k++) {
        printf("%s input (n = %d):\n", labels[k], n);
        report("bubble", bubble_sort, inputs[k], n);
        report("selection", selection_sort, inputs[k], n);
        report("insertion", insertion_sort, inputs[k], n);
    }
    return 0;
}
