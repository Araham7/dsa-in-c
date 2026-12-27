/*
 * 08_modular_arithmetic.c
 * -----------------------
 * Topic : Arithmetic "mod m" - keeping numbers small by taking remainders.
 *
 * Why: answers like "number of ways" grow astronomically, so problems ask for
 * the answer modulo a prime such as 1e9+7. These rules let us reduce at every step:
 *   (a + b) % m = ((a % m) + (b % m)) % m
 *   (a - b) % m = ((a % m) - (b % m) + m) % m      <- +m fixes negatives
 *   (a * b) % m = ((a % m) * (b % m)) % m
 *   (a / b) % m is NOT (a % m) / (b % m)  -> needs a modular inverse (next example)
 *
 * In C, % can return a NEGATIVE result: -7 % 3 == -1 (sign follows the dividend).
 */

#include <stdio.h>
#include <assert.h>

#define MOD 1000000007LL

long long mod_norm(long long a, long long m)    /* always in [0, m) */
{
    long long r = a % m;
    return r < 0 ? r + m : r;
}

long long add_mod(long long a, long long b) { return (a % MOD + b % MOD) % MOD; }
long long sub_mod(long long a, long long b) { return ((a % MOD - b % MOD) % MOD + MOD) % MOD; }
long long mul_mod(long long a, long long b) { return (a % MOD) * (b % MOD) % MOD; }
/* mul_mod is safe because both factors are < 1e9+7, product < ~1e18 < 9.2e18 */

int main(void)
{
    printf("-7 %% 3 in C          = %lld\n", -7LL % 3);
    printf("mod_norm(-7, 3)      = %lld\n", mod_norm(-7, 3));

    /* factorial of 100 mod 1e9+7: reduce after every multiplication */
    long long f = 1;
    for (int i = 1; i <= 100; i++) f = mul_mod(f, i);
    printf("100! mod 1e9+7       = %lld\n", f);
    assert(f == 437918130);

    /* 2^100 mod 1e9+7 by repeated doubling */
    long long p = 1;
    for (int i = 0; i < 100; i++) p = add_mod(p, p);
    printf("2^100 mod 1e9+7      = %lld\n", p);

    printf("sub_mod(3, 10)       = %lld (not negative)\n", sub_mod(3, 10));
    assert(sub_mod(3, 10) == MOD - 7);

    /* Clock analogy: hours are mod 12 */
    int now = 10, add = 5;
    printf("10 o'clock + 5 hours = %d o'clock\n", (now + add) % 12);

    /* Sum of 1..n mod MOD where n is huge: use the formula, careful with division */
    long long n = 1000000000000LL;               /* 10^12 */
    long long a = n % MOD, b = (n + 1) % MOD;
    /* n(n+1)/2: one of n, n+1 is even -> divide that one BEFORE reducing */
    long long s = (n % 2 == 0) ? mul_mod((n / 2) % MOD, b) : mul_mod(a, ((n + 1) / 2) % MOD);
    printf("1+2+...+10^12 mod p  = %lld\n", s);
    return 0;
}
