/* Example 09: DIVIDE AND CONQUER - the three steps on one problem.
 *
 *   DIVIDE   split the array in half
 *   CONQUER  solve each half recursively
 *   COMBINE  the best subarray is in the left half, in the right half, or it
 *            CROSSES the middle (best suffix of the left + best prefix of the right)
 * Recurrence T(n) = 2T(n/2) + O(n)  ->  O(n log n).
 * Kadane (Phase 3) does it in O(n) - D&C is not always the fastest, but the
 * pattern (and returning extra info from each half) is what segment trees
 * (Phase 9) use. A smarter combine that returns (sum, best prefix, best suffix,
 * best) from each half gives T(n) = 2T(n/2) + O(1) = O(n).
 * Both checked against Kadane.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

static long long mx(long long a, long long b) { return a > b ? a : b; }

long long dc(const int *a, int lo, int hi)             /* best non-empty subarray in a[lo..hi] */
{
    if (lo == hi) return a[lo];                        /* base case */
    int mid = (lo + hi) / 2;
    long long left = dc(a, lo, mid), right = dc(a, mid + 1, hi);
    long long s = 0, best_l = a[mid], best_r = a[mid + 1];
    for (int i = mid; i >= lo; i--) { s += a[i]; best_l = mx(best_l, s); }        /* best suffix of left */
    s = 0;
    for (int i = mid + 1; i <= hi; i++) { s += a[i]; best_r = mx(best_r, s); }    /* best prefix of right */
    return mx(mx(left, right), best_l + best_r);
}

typedef struct { long long sum, pre, suf, best; } Info;
Info dc_linear(const int *a, int lo, int hi)           /* O(n): each half returns 4 numbers */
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
