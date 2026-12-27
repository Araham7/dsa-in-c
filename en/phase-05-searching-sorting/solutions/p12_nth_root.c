/* Problem 12: Integer n-th root: the largest r with r^k <= x (x up to 10^18).
 *             Also report whether x is a perfect k-th power.
 * Binary search r in [0, x]; compute r^k carefully, stopping as soon as the
 * product exceeds x (so it never overflows).
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

/* returns 1 if r^k <= x (computed without overflow) */
static int pow_leq(unsigned long long r, int k, unsigned long long x)
{
    unsigned long long p = 1;
    for (int i = 0; i < k; i++) {
        if (r != 0 && p > x / r) return 0;        /* p * r would exceed x */
        p *= r;
    }
    return p <= x;
}

unsigned long long kth_root(unsigned long long x, int k)
{
    unsigned long long lo = 0, hi = x < 2 ? x : (x < 2000000000ULL ? x : 2000000000ULL);
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo + 1) / 2;   /* round up: lo = mid below */
        if (pow_leq(mid, k, x)) lo = mid; else hi = mid - 1;
    }
    return lo;
}

int main(void)
{
    assert(kth_root(27, 3) == 3 && kth_root(26, 3) == 2 && kth_root(1000000000000000000ULL, 2) == 1000000000ULL);
    assert(kth_root(1ULL << 60, 3) == 1ULL << 20 && kth_root(1, 5) == 1 && kth_root(0, 2) == 0);
    for (unsigned long long x = 0; x < 200000; x += 7)
        for (int k = 2; k <= 5; k++) {
            unsigned long long r = kth_root(x, k);
            assert(pow_leq(r, k, x) && !pow_leq(r + 1, k, x));
        }
    printf("cube root of 10^18 = %llu\np12 OK\n", kth_root(1000000000000000000ULL, 3));
    return 0;
}
