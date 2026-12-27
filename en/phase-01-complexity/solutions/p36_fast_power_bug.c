/* Problem 36: A student wrote this "fast" power function:
 *     long long power(long long x, int n) {
 *         if (n == 0) return 1;
 *         if (n % 2 == 0) return power(x, n/2) * power(x, n/2);
 *         return x * power(x, n/2) * power(x, n/2);
 *     }
 * (a) Write its recurrence and complexity.  T(n) = 2T(n/2) + O(1) -> Theta(n)  (no gain!)
 * (b) Fix it to Theta(log n).               T(n) = T(n/2) + O(1)  -> Theta(log n)
 * We count calls to prove it.
 */
#include <stdio.h>
#include <assert.h>

#define MOD 1000000007LL
static long long calls;

long long power_bad(long long x, int n)
{
    calls++;
    if (n == 0) return 1;
    long long r = power_bad(x, n / 2) * power_bad(x, n / 2) % MOD;  /* TWO calls */
    if (n % 2) r = r * x % MOD;
    return r;
}

long long power_good(long long x, int n)
{
    calls++;
    if (n == 0) return 1;
    long long half = power_good(x, n / 2);                          /* ONE call */
    long long r = half * half % MOD;
    if (n % 2) r = r * x % MOD;
    return r;
}

int main(void)
{
    for (int n = 1; n <= (1 << 20); n *= 4) {
        long long cb, cg;
        calls = 0; long long a = power_bad(3, n);  cb = calls;
        calls = 0; long long b = power_good(3, n); cg = calls;
        assert(a == b);
        printf("n=%8d  bad calls=%8lld  good calls=%3lld\n", n, cb, cg);
        assert(cb >= n);          /* linear (or worse) number of calls */
        assert(cg <= 22);         /* about log2(n) + 2 */
    }
    printf("p36 OK\n");
    return 0;
}
