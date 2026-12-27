/* Problem 12: Integer n-th root: sabse bada r jismein r^k <= x (x 10^18 tak).
 *             Saath hi batao ki x perfect k-th power hai ya nahi.
 * [0, x] mein r par binary search; r^k dhyaan se nikaalo, jaise hi
 * product x se bada ho ruk jao (taaki kabhi overflow na ho).
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

/* 1 return karta hai agar r^k <= x (bina overflow nikaala) */
static int pow_leq(unsigned long long r, int k, unsigned long long x)
{
    unsigned long long p = 1;
    for (int i = 0; i < k; i++) {
        if (r != 0 && p > x / r) return 0;        /* p * r x se zyada hoga */
        p *= r;
    }
    return p <= x;
}

unsigned long long kth_root(unsigned long long x, int k)
{
    unsigned long long lo = 0, hi = x < 2 ? x : (x < 2000000000ULL ? x : 2000000000ULL);
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo + 1) / 2;   /* upar round: neeche lo = mid */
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
