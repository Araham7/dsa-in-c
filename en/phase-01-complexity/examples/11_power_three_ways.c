/*
 * 11_power_three_ways.c
 * ---------------------
 * Topic : O(n) vs O(log n) for computing x^n (mod m), counting multiplications.
 *
 * Fast exponentiation idea:
 *   x^n = (x^(n/2))^2           if n even
 *   x^n = x * (x^(n/2))^2       if n odd
 * The exponent halves each step -> about log2(n) steps.
 * Phase 2 uses this a lot (modular arithmetic).
 */

#include <stdio.h>
#include <assert.h>

static long long mults;
#define MOD 1000000007LL

long long power_slow(long long x, long long n)          /* O(n) */
{
    long long r = 1;
    for (long long i = 0; i < n; i++) {
        r = r * x % MOD;
        mults++;
    }
    return r;
}

long long power_fast_rec(long long x, long long n)      /* O(log n), recursive */
{
    if (n == 0) return 1;
    long long half = power_fast_rec(x, n / 2);          /* ONE recursive call */
    mults++;
    long long r = half * half % MOD;
    if (n % 2 == 1) { r = r * x % MOD; mults++; }
    return r;
}

long long power_fast_iter(long long x, long long n)     /* O(log n), iterative */
{
    long long r = 1;
    x %= MOD;
    while (n > 0) {
        if (n & 1) { r = r * x % MOD; mults++; }        /* lowest bit set? */
        x = x * x % MOD;
        mults++;
        n >>= 1;                                        /* drop lowest bit */
    }
    return r;
}

int main(void)
{
    long long ns[] = {10, 1000, 1000000, 100000000};
    printf("%12s %14s %14s %14s\n", "n", "slow mults", "fast(rec)", "fast(iter)");
    for (int k = 0; k < 4; k++) {
        long long n = ns[k], a, b, c, s, f1, f2;
        mults = 0; a = power_slow(3, n);      s = mults;
        mults = 0; b = power_fast_rec(3, n);  f1 = mults;
        mults = 0; c = power_fast_iter(3, n); f2 = mults;
        assert(a == b && b == c);
        printf("%12lld %14lld %14lld %14lld\n", n, s, f1, f2);
    }
    /* WARNING: writing  power(x, n/2) * power(x, n/2)  (two calls) makes it
       T(n) = 2T(n/2) + 1 = O(n) again! Always store the half in a variable. */
    return 0;
}
