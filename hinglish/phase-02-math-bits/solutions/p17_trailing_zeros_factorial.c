/* Problem 17: n! ke peeche kitne zeros hain?
 *   Peeche ka zero = ek factor 10 = 2 * 5. 2 ke factors bahut hain, isliye 5 gino:
 *   zeros = n/5 + n/25 + n/125 + ...   (p = 5 ke liye Legendre ka formula)
 *   100! -> 20 + 4 = 24 zeros.  O(log n)
 * Saamanyikaran: n! mein prime p ka exponent = sum n / p^k.
 */
#include <stdio.h>
#include <assert.h>

long long trailing_zeros(long long n)
{
    long long z = 0;
    for (long long p = 5; p <= n; p *= 5) z += n / p;
    return z;
}

long long legendre(long long n, long long p)
{
    long long e = 0;
    while (n) { n /= p; e += n; }
    return e;
}

int main(void)
{
    assert(trailing_zeros(4) == 0);
    assert(trailing_zeros(5) == 1);
    assert(trailing_zeros(25) == 6);
    assert(trailing_zeros(100) == 24);
    assert(trailing_zeros(1000000000LL) == 249999998LL);

    /* chhote cases ko doubles se n! nikaalkar verify karein? Theek check use karo:
       factor 5 seedha gino */
    for (long long n = 1; n <= 500; n++) {
        long long fives = 0;
        for (long long k = 1; k <= n; k++) for (long long t = k; t % 5 == 0; t /= 5) fives++;
        assert(fives == trailing_zeros(n));
        assert(legendre(n, 5) == trailing_zeros(n));
    }
    assert(legendre(10, 2) == 8);     /* 10! = 2^8 * ... */
    printf("p17 OK\n");
    return 0;
}
