/* Problem 13: Koko eating bananas. piles[i] bananas; each hour Koko eats up to
 *             'speed' bananas from ONE pile. Smallest speed to finish in h hours?
 *   piles [3,6,7,11], h = 8 -> 4
 * hours(speed) = sum of ceil(pile / speed) - decreases as speed grows (monotone).
 * Binary search speed in [1, max pile].
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long hours(const int *p, int n, long long s)
{
    long long h = 0;
    for (int i = 0; i < n; i++) h += (p[i] + s - 1) / s;     /* ceil */
    return h;
}

long long min_speed(const int *p, int n, long long h)
{
    long long lo = 1, hi = 1;
    for (int i = 0; i < n; i++) if (p[i] > hi) hi = p[i];
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (hours(p, n, mid) <= h) hi = mid; else lo = mid + 1;
    }
    return lo;
}

int main(void)
{
    int a[] = {3, 6, 7, 11}, b[] = {30, 11, 23, 4, 20};
    assert(min_speed(a, 4, 8) == 4 && min_speed(b, 5, 5) == 30 && min_speed(b, 5, 6) == 23);
    int r[20];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 20);
        for (int i = 0; i < n; i++) r[i] = sc_rand(1, 60);
        long long h = n + sc_rand(0, 40), s = 1;
        while (hours(r, n, s) > h) s++;                       /* brute force */
        assert(min_speed(r, n, h) == s);
    }
    printf("p13 OK\n");
    return 0;
}
