/* Problem 18: e 10^18 tak ke liye a^e mod m nikaalo (iterative aur recursive),
 *             a < 0, a >= m, e = 0, aur m = 1 sambhalo.
 */
#include <stdio.h>
#include <assert.h>

long long pow_iter(long long a, long long e, long long m)
{
    long long r = 1 % m;                  /* 1 % 1 = 0 m == 1 ko sambhalta hai */
    a %= m;
    if (a < 0) a += m;
    while (e > 0) {
        if (e & 1) r = r * a % m;
        a = a * a % m;
        e >>= 1;
    }
    return r;
}

long long pow_rec(long long a, long long e, long long m)
{
    if (e == 0) return 1 % m;
    long long h = pow_rec(a, e / 2, m);   /* EK recursive call */
    h = h * h % m;
    if (e & 1) h = h * (((a % m) + m) % m) % m;
    return h;
}

int main(void)
{
    const long long M = 1000000007LL;
    assert(pow_iter(2, 10, M) == 1024);
    assert(pow_iter(2, 0, M) == 1);
    assert(pow_iter(5, 3, 1) == 0);
    assert(pow_iter(-2, 3, 7) == 6);              /* -8 mod 7 = 6 */
    assert(pow_iter(3, M - 1, M) == 1);           /* Fermat */
    for (long long e = 0; e < 200; e++)
        assert(pow_iter(123456789, e, M) == pow_rec(123456789, e, M));
    printf("2^(10^18) mod p = %lld\np18 OK\n", pow_iter(2, 1000000000000000000LL, M));
    return 0;
}
