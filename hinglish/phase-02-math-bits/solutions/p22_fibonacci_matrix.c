/* Problem 22: n 10^18 tak ke liye F(n) mod 1e9+7, O(log n) mein.
 *   [F(n+1) F(n)  ]   =   [1 1]^n
 *   [F(n)   F(n-1)]       [1 0]
 * 2x2 matrix ko binary exponentiation se n-th power tak uthao
 * (har squaring mein 8 guna, log n squarings).
 */
#include <stdio.h>
#include <assert.h>

#define P 1000000007LL
typedef struct { long long a, b, c, d; } Mat;    /* [a b; c d] */

Mat mul(Mat x, Mat y)
{
    Mat r;
    r.a = (x.a * y.a + x.b * y.c) % P;
    r.b = (x.a * y.b + x.b * y.d) % P;
    r.c = (x.c * y.a + x.d * y.c) % P;
    r.d = (x.c * y.b + x.d * y.d) % P;
    return r;
}

long long fib(long long n)
{
    Mat result = {1, 0, 0, 1};                   /* identity */
    Mat base = {1, 1, 1, 0};
    while (n > 0) {
        if (n & 1) result = mul(result, base);
        base = mul(base, base);
        n >>= 1;
    }
    return result.b;                             /* upar-daayi entry = F(n) */
}

int main(void)
{
    long long a = 0, b = 1;                      /* F(0), F(1) */
    for (int n = 0; n <= 1000; n++) {
        assert(fib(n) == a);
        long long t = (a + b) % P;
        a = b; b = t;
    }
    printf("F(10^18) mod p = %lld\n", fib(1000000000000000000LL));
    assert(fib(10) == 55 && fib(90) == 2880067194370816120LL % P);
    printf("p22 OK\n");
    return 0;
}
