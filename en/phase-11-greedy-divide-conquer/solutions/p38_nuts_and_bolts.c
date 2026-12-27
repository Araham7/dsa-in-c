/* Problem 38: NUTS AND BOLTS. n nuts and n bolts of distinct sizes, each nut fits
 *             exactly one bolt. You may only compare a NUT with a BOLT (never nut
 *             with nut, bolt with bolt). Match them all.
 * D&C like quicksort:
 *   1. pick a nut; partition the BOLTS around it (smaller / the match / bigger)
 *   2. use the MATCHING BOLT to partition the NUTS the same way
 *   3. now nuts and bolts are split into matching groups: recurse on both sides.
 * Expected O(n log n) comparisons with a random pivot.
 * The "compare" function counts nut-bolt comparisons, and we check that every nut
 * ends up paired with its bolt.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "rnd.h"

static long long comparisons;
static int cmp_nb(int nut, int bolt) { comparisons++; return (nut > bolt) - (nut < bolt); }

/* partition arr[lo..hi] around 'pivot' from the OTHER set; returns the index of the match */
static int partition(int *arr, int lo, int hi, int pivot, int arr_is_bolts)
{
    int i = lo;
    for (int j = lo; j < hi; j++) {
        int c = arr_is_bolts ? cmp_nb(pivot, arr[j]) : -cmp_nb(arr[j], pivot);   /* c > 0: arr[j] smaller than pivot */
        if (c > 0) { int t = arr[i]; arr[i] = arr[j]; arr[j] = t; i++; }
        else if (c == 0) { int t = arr[j]; arr[j] = arr[hi]; arr[hi] = t; j--; }   /* park the match at the end */
    }
    int t = arr[i]; arr[i] = arr[hi]; arr[hi] = t;     /* match goes between the two parts */
    return i;
}

void match(int *nuts, int *bolts, int lo, int hi)
{
    if (lo >= hi) return;
    int p = partition(bolts, lo, hi, nuts[lo + rnd(0, hi - lo)], 1);   /* random nut splits the bolts */
    int q = partition(nuts, lo, hi, bolts[p], 0);                      /* its bolt splits the nuts */
    assert(p == q);
    match(nuts, bolts, lo, p - 1);
    match(nuts, bolts, p + 1, hi);
}

int main(void)
{
    static int nuts[20000], bolts[20000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 20000);
        for (int i = 0; i < n; i++) nuts[i] = bolts[i] = i * 3 + 7;   /* distinct sizes */
        for (int i = n - 1; i > 0; i--) { int j = rnd(0, i), t = nuts[i]; nuts[i] = nuts[j]; nuts[j] = t; j = rnd(0, i); t = bolts[i]; bolts[i] = bolts[j]; bolts[j] = t; }
        comparisons = 0;
        match(nuts, bolts, 0, n - 1);
        for (int i = 0; i < n; i++) assert(nuts[i] == bolts[i]);
        if (it == 29) printf("n = %d: %lld nut-bolt comparisons (n log2 n is about %.0f)\n", n, comparisons, n * log2(n));
    }
    printf("p38 OK\n");
    return 0;
}
