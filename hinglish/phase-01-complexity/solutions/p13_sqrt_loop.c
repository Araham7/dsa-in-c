/* Problem 13:
 *   for (i = 1; i * i <= n; i++) work();
 * Jab tak i <= sqrt(n) chalta hai -> floor(sqrt n) iterations -> O(sqrt n)
 *
 * Variant (ye bhi O(sqrt n)):
 *   i = 0; s = 0;
 *   while (s <= n) { i++; s += i; }     // s = 1+2+...+i = i(i+1)/2 > n jab i ~ sqrt(2n)
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

long long count_a(long long n) { long long c = 0; for (long long i = 1; i * i <= n; i++) c++; return c; }
long long count_b(long long n) { long long i = 0, s = 0, c = 0; while (s <= n) { i++; s += i; c++; } return c; }

int main(void)
{
    for (long long n = 1; n <= 1000000000000LL; n = n * 11 + 7) {
        long long r = (long long)sqrtl((long double)n);
        while (r * r > n) r--;                 /* theek integer square root */
        while ((r + 1) * (r + 1) <= n) r++;
        assert(count_a(n) == r);
        long long b = count_b(n);
        assert(b >= sqrt(2.0 * n) - 2 && b <= sqrt(2.0 * n) + 2);
    }
    printf("n=1e12: count_a = %lld, count_b = %lld\np13 OK\n",
           count_a(1000000000000LL), count_b(1000000000000LL));
    return 0;
}
