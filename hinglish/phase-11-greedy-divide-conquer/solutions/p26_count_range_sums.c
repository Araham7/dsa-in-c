/* Problem 26: Woh subarrays gino jinka sum [lower, upper] mein ho.
 * Prefix sums P[0..n]; jodiyan i < j gino jahan lower <= P[j] - P[i] <= upper.
 * Merge sort ke andar DIVIDE AND CONQUER: P ke har aadhe ko sort karne ke baad, LEFT half
 * ke har i ke liye RIGHT half mein valid j's sorted kram mein ek contiguous window banate hain
 * - aur window i badhne par sirf right khiskti hai (two pointers).
 * T(n) = 2T(n/2) + O(n) = O(n log n). O(n^2) se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static long long *tmp;
static long long rec(long long *p, int lo, int hi, long long lower, long long upper)   /* p[lo..hi) */
{
    if (hi - lo <= 1) return 0;
    int mid = (lo + hi) / 2;
    long long cnt = rec(p, lo, mid, lower, upper) + rec(p, mid, hi, lower, upper);
    int a = mid, b = mid;                              /* right half mein window [a, b) */
    for (int i = lo; i < mid; i++) {
        while (a < hi && p[a] - p[i] < lower) a++;
        while (b < hi && p[b] - p[i] <= upper) b++;
        cnt += b - a;
    }
    int i = lo, j = mid, k = lo;                       /* merge */
    while (i < mid || j < hi) tmp[k++] = (j >= hi || (i < mid && p[i] <= p[j])) ? p[i++] : p[j++];
    for (k = lo; k < hi; k++) p[k] = tmp[k];
    return cnt;
}

long long count_range_sum(const int *a, int n, long long lower, long long upper)
{
    long long *p = malloc((n + 1) * sizeof(long long));
    tmp = malloc((n + 1) * sizeof(long long));
    p[0] = 0;
    for (int i = 0; i < n; i++) p[i + 1] = p[i] + a[i];
    long long r = rec(p, 0, n + 1, lower, upper);
    free(p); free(tmp);
    return r;
}

int main(void)
{
    int a[] = {-2, 5, -1};
    assert(count_range_sum(a, 3, -2, 2) == 3);
    int x[1500];
    for (int it = 0; it < 300; it++) {
        int n = rnd(0, 1500);
        for (int i = 0; i < n; i++) x[i] = rnd(-20, 20);
        long long lo = rnd(-30, 30), hi = lo + rnd(0, 30), want = 0;
        for (int i = 0; i < n; i++) { long long s = 0; for (int j = i; j < n; j++) { s += x[j]; want += s >= lo && s <= hi; } }
        assert(count_range_sum(x, n, lo, hi) == want);
    }
    printf("p26 OK\n");
    return 0;
}
