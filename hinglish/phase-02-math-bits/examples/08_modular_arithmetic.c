/*
 * 08_modular_arithmetic.c
 * -----------------------
 * Topic : "mod m" arithmetic - remainders lekar numbers chhote rakhna.
 *
 * Kyun: "kitne tareeke" jaise jawab bahut bade ho jaate hain, isliye problems
 * jawab 1e9+7 jaise prime ke modulo mein maangte hain. Ye niyam hamein har step par ghatane dete hain:
 *   (a + b) % m = ((a % m) + (b % m)) % m
 *   (a - b) % m = ((a % m) - (b % m) + m) % m      <- +m negatives theek karta hai
 *   (a * b) % m = ((a % m) * (b % m)) % m
 *   (a / b) % m (a % m) / (b % m) NAHI hai  -> modular inverse chahiye (agla example)
 *
 * C mein % NEGATIVE result de sakta hai: -7 % 3 == -1 (sign dividend ka hota hai).
 */

#include <stdio.h>
#include <assert.h>

#define MOD 1000000007LL

long long mod_norm(long long a, long long m)    /* hamesha [0, m) mein */
{
    long long r = a % m;
    return r < 0 ? r + m : r;
}

long long add_mod(long long a, long long b) { return (a % MOD + b % MOD) % MOD; }
long long sub_mod(long long a, long long b) { return ((a % MOD - b % MOD) % MOD + MOD) % MOD; }
long long mul_mod(long long a, long long b) { return (a % MOD) * (b % MOD) % MOD; }
/* mul_mod safe hai kyunki dono factors < 1e9+7 hain, guna < ~1e18 < 9.2e18 */

int main(void)
{
    printf("-7 %% 3 in C          = %lld\n", -7LL % 3);
    printf("mod_norm(-7, 3)      = %lld\n", mod_norm(-7, 3));

    /* 100 ka factorial mod 1e9+7: har guna ke baad ghatao */
    long long f = 1;
    for (int i = 1; i <= 100; i++) f = mul_mod(f, i);
    printf("100! mod 1e9+7       = %lld\n", f);
    assert(f == 437918130);

    /* baar baar double karke 2^100 mod 1e9+7 */
    long long p = 1;
    for (int i = 0; i < 100; i++) p = add_mod(p, p);
    printf("2^100 mod 1e9+7      = %lld\n", p);

    printf("sub_mod(3, 10)       = %lld (not negative)\n", sub_mod(3, 10));
    assert(sub_mod(3, 10) == MOD - 7);

    /* Ghadi ki upma: ghante mod 12 hain */
    int now = 10, add = 5;
    printf("10 o'clock + 5 hours = %d o'clock\n", (now + add) % 12);

    /* 1..n ka jod mod MOD jahan n bahut bada hai: formula use karo, bhaag mein dhyaan */
    long long n = 1000000000000LL;               /* 10^12 */
    long long a = n % MOD, b = (n + 1) % MOD;
    /* n(n+1)/2: n, n+1 mein se ek even hai -> ghatane se PEHLE usi ko bhaag do */
    long long s = (n % 2 == 0) ? mul_mod((n / 2) % MOD, b) : mul_mod(a, ((n + 1) / 2) % MOD);
    printf("1+2+...+10^12 mod p  = %lld\n", s);
    return 0;
}
