/* प्रश्न 38: NUTS AND BOLTS। अलग sizes के n nuts और n bolts, हर nut
 *             ठीक एक bolt में fit होता है। आप सिर्फ़ NUT को BOLT से compare कर सकते हैं (कभी nut
 *             को nut से, bolt को bolt से नहीं)। सबको match करें।
 * Quicksort जैसा D&C:
 *   1. एक nut चुनें; BOLTS को उसके आस-पास partition करें (छोटे / match / बड़े)
 *   2. MATCHING BOLT से NUTS को उसी तरह partition करें
 *   3. अब nuts और bolts matching groups में बँटे हैं: दोनों ओर recurse करें।
 * Random pivot के साथ अपेक्षित O(n log n) comparisons।
 * "compare" function nut-bolt comparisons गिनता है, और हम जाँचते हैं कि हर nut
 * अपने bolt के साथ जोड़ी में ख़त्म होता है।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "rnd.h"

static long long comparisons;
static int cmp_nb(int nut, int bolt) { comparisons++; return (nut > bolt) - (nut < bolt); }

/* arr[lo..hi] को दूसरे set के 'pivot' के आस-पास partition करें; match का index लौटाता है */
static int partition(int *arr, int lo, int hi, int pivot, int arr_is_bolts)
{
    int i = lo;
    for (int j = lo; j < hi; j++) {
        int c = arr_is_bolts ? cmp_nb(pivot, arr[j]) : -cmp_nb(arr[j], pivot);   /* c > 0: arr[j] pivot से छोटा */
        if (c > 0) { int t = arr[i]; arr[i] = arr[j]; arr[j] = t; i++; }
        else if (c == 0) { int t = arr[j]; arr[j] = arr[hi]; arr[hi] = t; j--; }   /* match को end पर रखें */
    }
    int t = arr[i]; arr[i] = arr[hi]; arr[hi] = t;     /* match दो हिस्सों के बीच जाता है */
    return i;
}

void match(int *nuts, int *bolts, int lo, int hi)
{
    if (lo >= hi) return;
    int p = partition(bolts, lo, hi, nuts[lo + rnd(0, hi - lo)], 1);   /* random nut bolts को बाँटता है */
    int q = partition(nuts, lo, hi, bolts[p], 0);                      /* उसका bolt nuts को बाँटता है */
    assert(p == q);
    match(nuts, bolts, lo, p - 1);
    match(nuts, bolts, p + 1, hi);
}

int main(void)
{
    static int nuts[20000], bolts[20000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 20000);
        for (int i = 0; i < n; i++) nuts[i] = bolts[i] = i * 3 + 7;   /* अलग sizes */
        for (int i = n - 1; i > 0; i--) { int j = rnd(0, i), t = nuts[i]; nuts[i] = nuts[j]; nuts[j] = t; j = rnd(0, i); t = bolts[i]; bolts[i] = bolts[j]; bolts[j] = t; }
        comparisons = 0;
        match(nuts, bolts, 0, n - 1);
        for (int i = 0; i < n; i++) assert(nuts[i] == bolts[i]);
        if (it == 29) printf("n = %d: %lld nut-bolt comparisons (n log2 n is about %.0f)\n", n, comparisons, n * log2(n));
    }
    printf("p38 OK\n");
    return 0;
}
