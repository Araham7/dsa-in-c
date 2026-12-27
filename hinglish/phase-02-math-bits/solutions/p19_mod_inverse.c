/* Problem 19: Modular inverse do tareekon se + mod p bhaag.
 *   (a) Fermat (p prime):   a^(p-2)
 *   (b) Extended Euclid:    kisi bhi m ke liye kaam karta hai jab gcd(a, m) = 1
 *   (c) 1..n ke inverses O(n) mein:  inv[i] = -(p / i) * inv[p % i] mod p
 *       (p = (p/i)*i + p%i ko mod p lene se)
 */
#include <stdio.h>
#include <assert.h>

#define P 1000000007LL

long long pw(long long a, long long e, long long m) { long long r = 1; a %= m; while (e) { if (e & 1) r = r * a % m; a = a * a % m; e >>= 1; } return r; }

long long ext_gcd(long long a, long long b, long long *x, long long *y)
{
    if (!b) { *x = 1; *y = 0; return a; }
    long long x1, y1, g = ext_gcd(b, a % b, &x1, &y1);
    *x = y1; *y = x1 - (a / b) * y1;
    return g;
}

long long inv_euclid(long long a, long long m)
{
    long long x, y, g = ext_gcd((a % m + m) % m, m, &x, &y);
    return g == 1 ? (x % m + m) % m : -1;
}

int main(void)
{
    for (long long a = 1; a < 2000; a++) {
        long long i1 = pw(a, P - 2, P), i2 = inv_euclid(a, P);
        assert(i1 == i2 && a * i1 % P == 1);
    }
    assert(inv_euclid(6, 9) == -1);           /* gcd 3 */
    assert(inv_euclid(5, 12) == 5);           /* 25 = 1 mod 12 */

    static long long inv[100001];
    inv[1] = 1;
    for (int i = 2; i <= 100000; i++)
        inv[i] = (P - (P / i) * inv[P % i] % P) % P;
    for (int i = 1; i <= 100000; i++) assert(i * inv[i] % P == 1);

    /* bhaag: (7/2) mod P ko 2 se guna karne par 7 aana chahiye */
    long long q = 7 * inv[2] % P;
    assert(q * 2 % P == 7);
    printf("7/2 mod p = %lld\np19 OK\n", q);
    return 0;
}
