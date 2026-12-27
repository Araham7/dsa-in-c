/*
 * 09_mod_pow_inverse.c
 * --------------------
 * विषय : तेज़ मॉड्यूलर घातांक और मॉड्यूलर व्युत्क्रम।
 *
 * तेज़ power (binary exponentiation), O(log e):
 *   3^13, 13 = 1101b  ->  3^13 = 3^8 * 3^4 * 3^1
 *   e के बिट पर चलें; हर चरण आधार का वर्ग करें; बिट 1 हो तो गुणा करें।
 *
 * a का मॉड्यूलर व्युत्क्रम (mod m): वह संख्या x जहाँ a*x = 1 (mod m)।
 *   तभी होता है जब gcd(a, m) == 1।
 *   (1) अगर m अभाज्य है (Fermat's little theorem): a^(m-1) = 1  =>  a^(-1) = a^(m-2)।
 *   (2) सामान्य रूप से: extended Euclid a*x + m*y = 1 हल करता है, और x व्युत्क्रम है।
 *
 * Mod p भाग:  (a / b) mod p = a * inverse(b) mod p
 */

#include <stdio.h>
#include <assert.h>

#define MOD 1000000007LL

long long power_mod(long long base, long long e, long long m)
{
    long long result = 1;
    base %= m;
    if (base < 0) base += m;
    while (e > 0) {
        if (e & 1) result = result * base % m;    /* वर्तमान बिट 1 है */
        base = base * base % m;                   /* base^(2^k) */
        e >>= 1;                                  /* अगला बिट */
    }
    return result;
}

long long inverse_fermat(long long a, long long p)   /* p अभाज्य होना चाहिए, a % p != 0 */
{
    return power_mod(a, p - 2, p);
}

long long ext_gcd(long long a, long long b, long long *x, long long *y)
{
    if (b == 0) { *x = 1; *y = 0; return a; }
    long long x1, y1, g = ext_gcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

/* कोई व्युत्क्रम न हो तो -1 लौटाता है */
long long inverse_euclid(long long a, long long m)
{
    long long x, y;
    long long g = ext_gcd(((a % m) + m) % m, m, &x, &y);
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

int main(void)
{
    printf("3^13 mod 1e9+7        = %lld (exact 1594323)\n", power_mod(3, 13, MOD));
    printf("2^(10^18) mod 1e9+7   = %lld (60 loop steps only)\n", power_mod(2, 1000000000000000000LL, MOD));

    long long inv3 = inverse_fermat(3, MOD);
    printf("inverse of 3 mod p    = %lld, check 3*inv = %lld\n", inv3, 3 * inv3 % MOD);
    assert(3 * inv3 % MOD == 1);

    printf("inverse of 3 mod 11   = %lld (3*4 = 12 = 1 mod 11)\n", inverse_euclid(3, 11));
    printf("inverse of 4 mod 10   = %lld (gcd 2: none)\n", inverse_euclid(4, 10));
    printf("inverse of 7 mod 26   = %lld (works for non-prime m)\n", inverse_euclid(7, 26));
    assert(inverse_euclid(3, 11) == 4 && inverse_euclid(4, 10) == -1 && 7 * inverse_euclid(7, 26) % 26 == 1);

    /* Mod p भाग: 10 / 4 को 2.5 जैसा व्यवहार करना चाहिए; mod दुनिया में 10 * inv(4) */
    long long q = 10 * inverse_fermat(4, MOD) % MOD;
    printf("10/4 mod p            = %lld, times 4 gives %lld\n", q, q * 4 % MOD);
    return 0;
}
