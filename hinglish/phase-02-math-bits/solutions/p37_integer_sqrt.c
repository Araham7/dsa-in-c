/* Problem 37: 0 <= n <= 10^18 ke liye sirf integers se floor(sqrt(n)).
 *   (a) [0, 10^9+] mein jawab par binary search:  O(log n)
 *       overflow se bachne ke liye "mid * mid <= n" ko "mid <= n / mid" ke roop mein test karo
 *   (b) Newton ka tareeka: x_{k+1} = (x + n/x) / 2, bahut tezi se converge karta hai
 * Saath hi: kya n perfect square hai?
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

long long isqrt_bs(long long n)
{
    long long lo = 0, hi = n < 2 ? n : 1500000000LL;   /* sqrt(10^18) = 10^9 */
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (mid <= n / mid) lo = mid; else hi = mid - 1;
    }
    return lo;
}

long long isqrt_newton(long long n)
{
    if (n < 2) return n;
    long long x = n, y = (x + 1) / 2;
    while (y < x) {                                    /* floor(sqrt) tak sakhti se ghatta hai */
        x = y;
        y = (x + n / x) / 2;
    }
    return x;
}

int is_square(long long n) { long long r = isqrt_bs(n); return r * r == n; }

int main(void)
{
    for (long long n = 0; n < 200000; n++) {
        long long r = isqrt_bs(n);
        assert(r * r <= n && (r + 1) * (r + 1) > n);
        assert(r == isqrt_newton(n));
    }
    long long big[] = {999999999999999999LL, 1000000000000000000LL, 999999998000000001LL};
    for (int i = 0; i < 3; i++) assert(isqrt_bs(big[i]) == isqrt_newton(big[i]));
    assert(isqrt_bs(1000000000000000000LL) == 1000000000LL);
    assert(is_square(999999998000000001LL));           /* (999999999)^2 */
    assert(!is_square(999999998000000002LL));
    printf("p37 OK\n");
    return 0;
}
