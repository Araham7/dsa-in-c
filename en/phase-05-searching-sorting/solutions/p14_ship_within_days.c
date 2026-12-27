/* Problem 14: Ship packages (in order) within D days: minimum ship capacity.
 * lo = heaviest package, hi = total weight. Greedy day count is the test.
 * Verified against trying every capacity.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static int days_needed(const int *w, int n, long long cap)
{
    int d = 1;
    long long load = 0;
    for (int i = 0; i < n; i++) {
        if (load + w[i] > cap) { d++; load = 0; }
        load += w[i];
    }
    return d;
}

long long ship(const int *w, int n, int D)
{
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) { if (w[i] > lo) lo = w[i]; hi += w[i]; }
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (days_needed(w, n, mid) <= D) hi = mid; else lo = mid + 1;
    }
    return lo;
}

int main(void)
{
    int a[] = {3, 2, 2, 4, 1, 4};
    assert(ship(a, 6, 3) == 6);
    int r[25];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 25), D = sc_rand(1, 25), mx = 0;
        for (int i = 0; i < n; i++) { r[i] = sc_rand(1, 20); if (r[i] > mx) mx = r[i]; }
        long long c = mx;
        while (days_needed(r, n, c) > D) c++;
        assert(ship(r, n, D) == c);
    }
    printf("p14 OK\n");
    return 0;
}
