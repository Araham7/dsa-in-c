/* प्रश्न 37: 0 <= n <= 10^18 के लिए सिर्फ़ पूर्णांकों से floor(sqrt(n))।
 *   (a) [0, 10^9+] में उत्तर पर binary search:  O(log n)
 *       ओवरफ़्लो से बचने के लिए "mid * mid <= n" को "mid <= n / mid" के रूप में जाँचें
 *   (b) Newton की विधि: x_{k+1} = (x + n/x) / 2, बहुत तेज़ी से अभिसरित होती है
 * साथ ही: क्या n पूर्ण वर्ग है?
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
    while (y < x) {                                    /* floor(sqrt) तक सख़्ती से घटता है */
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
