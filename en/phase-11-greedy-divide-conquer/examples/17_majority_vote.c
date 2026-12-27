/* Example 17: MAJORITY element (appears more than n/2 times) - three ways.
 *   (a) divide and conquer: the majority of the whole must be the majority of at
 *       least one half; count both candidates in the full range. O(n log n).
 *   (b) BOYER-MOORE voting: keep a candidate and a counter; equal element +1,
 *       different -1, counter 0 -> new candidate. Pairs of different elements
 *       cancel out, and the majority can't be cancelled completely. O(n), O(1) memory.
 *       Then VERIFY with a second pass (there might be no majority).
 *   (c) hash/sort - the obvious way, for checking.
 * Real life: an election counted with a single tally (Boyer-Moore), or sensor
 * fusion: three redundant sensors, take the value at least two agree on.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

static int count(const int *a, int lo, int hi, int x) { int c = 0; for (int i = lo; i <= hi; i++) c += a[i] == x; return c; }

/* returns the majority of a[lo..hi] or -1 if none (values are >= 0) */
int maj_dc(const int *a, int lo, int hi)
{
    if (lo == hi) return a[lo];
    int mid = (lo + hi) / 2, l = maj_dc(a, lo, mid), r = maj_dc(a, mid + 1, hi);
    int need = (hi - lo + 1) / 2;
    if (l >= 0 && count(a, lo, hi, l) > need) return l;
    if (r >= 0 && count(a, lo, hi, r) > need) return r;
    return -1;
}

int maj_boyer_moore(const int *a, int n)
{
    int cand = -1, c = 0;
    for (int i = 0; i < n; i++) {
        if (c == 0) { cand = a[i]; c = 1; }
        else c += a[i] == cand ? 1 : -1;
    }
    return count(a, 0, n - 1, cand) > n / 2 ? cand : -1;   /* verify */
}

int main(void)
{
    int a[] = {2, 2, 1, 1, 1, 2, 2};
    assert(maj_dc(a, 0, 6) == 2 && maj_boyer_moore(a, 7) == 2);
    int x[1000];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 1000), v = rnd(0, 5);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 1) ? v : rnd(0, 5);   /* often a majority, sometimes not */
        int want = -1, c[6] = {0};
        for (int i = 0; i < n; i++) c[x[i]]++;
        for (int k = 0; k < 6; k++) if (c[k] > n / 2) want = k;
        assert(maj_dc(x, 0, n - 1) == want && maj_boyer_moore(x, n) == want);
    }
    printf("majority element OK\n");
    return 0;
}
