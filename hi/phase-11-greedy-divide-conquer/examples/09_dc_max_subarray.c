/* उदाहरण 09: DIVIDE AND CONQUER - एक प्रश्न पर तीन कदम।
 *
 *   DIVIDE   ऐरे को आधे में तोड़ें
 *   CONQUER  हर आधे को recursively हल करें
 *   COMBINE  best subarray left half में है, right half में, या वह
 *            बीच को पार करता है (left का best suffix + right का best prefix)
 * Recurrence T(n) = 2T(n/2) + O(n)  ->  O(n log n).
 * Kadane (Phase 3) इसे O(n) में करता है - D&C हमेशा सबसे तेज़ नहीं, पर यह
 * pattern (और हर आधे से अतिरिक्त जानकारी लौटाना) वह है जो segment trees
 * (Phase 9) इस्तेमाल करते हैं। एक समझदार combine जो हर आधे से (sum, best prefix, best suffix,
 * best) लौटाए T(n) = 2T(n/2) + O(1) = O(n) देता है।
 * दोनों Kadane से जाँचे गए।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

static long long mx(long long a, long long b) { return a > b ? a : b; }

long long dc(const int *a, int lo, int hi)             /* a[lo..hi] में best non-empty subarray */
{
    if (lo == hi) return a[lo];                        /* base case */
    int mid = (lo + hi) / 2;
    long long left = dc(a, lo, mid), right = dc(a, mid + 1, hi);
    long long s = 0, best_l = a[mid], best_r = a[mid + 1];
    for (int i = mid; i >= lo; i--) { s += a[i]; best_l = mx(best_l, s); }        /* left का best suffix */
    s = 0;
    for (int i = mid + 1; i <= hi; i++) { s += a[i]; best_r = mx(best_r, s); }    /* right का best prefix */
    return mx(mx(left, right), best_l + best_r);
}

typedef struct { long long sum, pre, suf, best; } Info;
Info dc_linear(const int *a, int lo, int hi)           /* O(n): हर आधा 4 संख्याएँ लौटाता है */
{
    if (lo == hi) { Info x = {a[lo], a[lo], a[lo], a[lo]}; return x; }
    int mid = (lo + hi) / 2;
    Info L = dc_linear(a, lo, mid), R = dc_linear(a, mid + 1, hi), r;
    r.sum = L.sum + R.sum;
    r.pre = mx(L.pre, L.sum + R.pre);
    r.suf = mx(R.suf, R.sum + L.suf);
    r.best = mx(mx(L.best, R.best), L.suf + R.pre);
    return r;
}

int main(void)
{
    int a[2000];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 2000);
        for (int i = 0; i < n; i++) a[i] = rnd(-50, 50);
        long long best = a[0], cur = 0;
        for (int i = 0; i < n; i++) { cur = cur > 0 ? cur + a[i] : a[i]; if (cur > best) best = cur; }
        assert(dc(a, 0, n - 1) == best && dc_linear(a, 0, n - 1).best == best);
    }
    printf("divide-and-conquer max subarray OK\n");
    return 0;
}
