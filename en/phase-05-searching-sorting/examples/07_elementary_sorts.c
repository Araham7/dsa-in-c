/*
 * 07_elementary_sorts.c
 * ---------------------
 * Topic : The three O(n^2) sorts, with comparison and swap counters.
 *
 * BUBBLE SORT    : repeatedly swap adjacent out-of-order pairs; after pass k the
 *                  k largest are in place. Stop early if a pass makes no swap.
 * SELECTION SORT : find the minimum of the unsorted part, swap it to the front.
 *                  Always n(n-1)/2 comparisons, but at most n-1 swaps.
 * INSERTION SORT : take the next element and slide it left into the sorted part
 *                  (like sorting playing cards in your hand). O(n) if almost sorted.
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
        for (int j = 0; j < n - 1 - pass; j++) {     /* last 'pass' items already in place */
            cmps++;
            if (a[j] > a[j + 1]) { swap(&a[j], &a[j + 1]); swapped = 1; }
        }
        if (!swapped) break;                          /* already sorted: stop early */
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
            if (a[j] <= key) break;          /* <= keeps equal elements in order (stable) */
            a[j + 1] = a[j];                 /* shift right (a "move", counted as a swap) */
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
