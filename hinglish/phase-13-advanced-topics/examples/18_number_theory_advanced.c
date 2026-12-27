/* Example 18: Phase 2 se aage number theory.
 *   (a) MILLER-RABIN primality test - bases {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37} ke saath
 *       saare 64-bit numbers ke liye deterministic. a*b mod n mein overflow se bachne ke liye 128-bit multiplication
 *       (unsigned __int128, ek GCC extension) use karta hai.
 *   (b) EXTENDED EUCLID: a x + b y = gcd(a, b) wale x, y dhoondhta hai -> modular INVERSE
 *       a^-1 mod m tabhi hai jab gcd(a, m) = 1.
 *   (c) CHINESE REMAINDER THEOREM: x = a1 (mod m1), x = a2 (mod m2) ko ek
 *       congruence mod lcm(m1, m2) mein jodo (ya pakdo ki koi nahi hai).
 *   (d) LINEAR SIEVE: N tak primes aur har number ka sabse chhota prime factor
 *       O(N) mein -> koi bhi n <= N O(log n) mein factorise karo.
 * Asli zindagi: RSA key generation (bade primes, inverses), CRT RSA decryption tez karta hai,
 * hash table sizes, periodic events schedule karna ("6-min aur 10-min
 * timers ek saath kab chalte hain?").
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef unsigned long long u64;
typedef unsigned __int128 u128;

static u64 mulmod(u64 a, u64 b, u64 m) { return (u64)((u128)a * b % m); }
static u64 powmod(u64 a, u64 e, u64 m) { u64 r = 1 % m; a %= m; while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; } return r; }

int is_prime(u64 n)
{
    if (n < 2) return 0;
    static const u64 small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; i++) if (n % small[i] == 0) return n == small[i];
    u64 d = n - 1; int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }                /* n - 1 = d * 2^s */
    for (int i = 0; i < 12; i++) {
        u64 x = powmod(small[i], d, n);
        if (x == 1 || x == n - 1) continue;
        int composite = 1;
        for (int r = 1; r < s && composite; r++) { x = mulmod(x, x, n); if (x == n - 1) composite = 0; }
        if (composite) return 0;                       /* yeh base ek witness hai */
    }
    return 1;
}

long long ext_gcd(long long a, long long b, long long *x, long long *y)
{
    if (!b) { *x = 1; *y = 0; return a; }
    long long x1, y1, g = ext_gcd(b, a % b, &x1, &y1);
    *x = y1; *y = x1 - (a / b) * y1;
    return g;
}
long long mod_inverse(long long a, long long m) { long long x, y; if (ext_gcd(((a % m) + m) % m, m, &x, &y) != 1) return -1; return ((x % m) + m) % m; }

/* x = a1 mod m1 aur x = a2 mod m2 jodo; asambhav ho to 0 return karta hai */
int crt(long long a1, long long m1, long long a2, long long m2, long long *a, long long *m)
{
    long long p, q, g = ext_gcd(m1, m2, &p, &q);
    if ((a2 - a1) % g) return 0;
    long long l = m1 / g * m2;
    long long t = (long long)((__int128)((a2 - a1) / g) * p % (m2 / g));   /* m1 t = a2 - a1 (mod m2) hal karo */
    *a = (long long)((((__int128)a1 + (__int128)m1 * t) % l + l) % l);
    *m = l;
    return 1;
}

#define N 100000
static int spf[N + 1], primes[N], np;
void linear_sieve(void)
{
    for (int i = 2; i <= N; i++) {
        if (!spf[i]) { spf[i] = i; primes[np++] = i; }
        for (int j = 0; j < np && primes[j] <= spf[i] && (long long)i * primes[j] <= N; j++) spf[i * primes[j]] = primes[j];   /* har composite ek baar mark */
    }
}

int main(void)
{
    linear_sieve();
    for (int n = 0; n <= N; n++) assert(is_prime((u64)n) == (n >= 2 && spf[n] == n));
    assert(is_prime(1000000007ULL) && is_prime(18446744073709551557ULL) && !is_prime(3215031751ULL) && !is_prime(1000000007ULL * 998244353ULL));
    printf("2^64 - 59 = 18446744073709551557 is prime: %d\n", is_prime(18446744073709551557ULL));
    for (int it = 0; it < 20000; it++) {
        long long m = rnd(2, 100000), a = rnd(0, (int)m - 1), inv = mod_inverse(a, m);
        long long x, y, g = ext_gcd(a, m, &x, &y);
        assert(a * x + m * y == g);
        if (g == 1) assert(a * inv % m == 1); else assert(inv == -1);
        long long m1 = rnd(1, 60), m2 = rnd(1, 60), a1 = rnd(0, (int)m1 - 1), a2 = rnd(0, (int)m2 - 1), r, md;
        int ok = crt(a1, m1, a2, m2, &r, &md), want = -1;
        for (int v = 0; v < m1 * m2 && want < 0; v++) if (v % m1 == a1 && v % m2 == a2) want = v;
        assert(ok == (want >= 0));
        if (ok) assert(r == want);                     /* sabse chhota non-negative solution, lcm ke mod unique */
        int n = rnd(2, N), prod = 1;                   /* spf se factorise karo */
        for (int t = n; t > 1; t /= spf[t]) { assert(n % spf[t] == 0 && spf[spf[t]] == spf[t]); prod *= spf[t]; }
        assert(prod == n);
    }
    long long r, md;
    crt(0, 6, 0, 10, &r, &md);
    printf("timers every 6 and 10 minutes fire together every %lld minutes\n", md);
    printf("number theory OK\n");
    return 0;
}
