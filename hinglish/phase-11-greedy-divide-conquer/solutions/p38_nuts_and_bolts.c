/* Problem 38: NUTS AND BOLTS. Alag sizes ke n nuts aur n bolts, har nut
 *             exact ek bolt mein fit hota hai. Tum sirf NUT ko BOLT se compare kar sakte ho (kabhi nut
 *             ko nut se, bolt ko bolt se nahi). Sabko match karo.
 * Quicksort jaisa D&C:
 *   1. ek nut chuno; BOLTS ko uske aas-paas partition karo (chhote / match / bade)
 *   2. MATCHING BOLT se NUTS ko usi tarah partition karo
 *   3. ab nuts aur bolts matching groups mein bante hain: dono taraf recurse karo.
 * Random pivot ke saath expected O(n log n) comparisons.
 * "compare" function nut-bolt comparisons ginta hai, aur hum check karte hain ki har nut
 * apne bolt ke saath jod mein khatam hota hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "rnd.h"

static long long comparisons;
static int cmp_nb(int nut, int bolt) { comparisons++; return (nut > bolt) - (nut < bolt); }

/* arr[lo..hi] ko DOOSRE set ke 'pivot' ke aas-paas partition karo; match ka index return karta hai */
static int partition(int *arr, int lo, int hi, int pivot, int arr_is_bolts)
{
    int i = lo;
    for (int j = lo; j < hi; j++) {
        int c = arr_is_bolts ? cmp_nb(pivot, arr[j]) : -cmp_nb(arr[j], pivot);   /* c > 0: arr[j] pivot se chhota */
        if (c > 0) { int t = arr[i]; arr[i] = arr[j]; arr[j] = t; i++; }
        else if (c == 0) { int t = arr[j]; arr[j] = arr[hi]; arr[hi] = t; j--; }   /* match ko end par rakho */
    }
    int t = arr[i]; arr[i] = arr[hi]; arr[hi] = t;     /* match do hisson ke beech jaata hai */
    return i;
}

void match(int *nuts, int *bolts, int lo, int hi)
{
    if (lo >= hi) return;
    int p = partition(bolts, lo, hi, nuts[lo + rnd(0, hi - lo)], 1);   /* random nut bolts ko baantta hai */
    int q = partition(nuts, lo, hi, bolts[p], 0);                      /* uska bolt nuts ko baantta hai */
    assert(p == q);
    match(nuts, bolts, lo, p - 1);
    match(nuts, bolts, p + 1, hi);
}

int main(void)
{
    static int nuts[20000], bolts[20000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 20000);
        for (int i = 0; i < n; i++) nuts[i] = bolts[i] = i * 3 + 7;   /* alag sizes */
        for (int i = n - 1; i > 0; i--) { int j = rnd(0, i), t = nuts[i]; nuts[i] = nuts[j]; nuts[j] = t; j = rnd(0, i); t = bolts[i]; bolts[i] = bolts[j]; bolts[j] = t; }
        comparisons = 0;
        match(nuts, bolts, 0, n - 1);
        for (int i = 0; i < n; i++) assert(nuts[i] == bolts[i]);
        if (it == 29) printf("n = %d: %lld nut-bolt comparisons (n log2 n is about %.0f)\n", n, comparisons, n * log2(n));
    }
    printf("p38 OK\n");
    return 0;
}
