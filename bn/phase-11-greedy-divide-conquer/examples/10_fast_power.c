/* উদাহরণ 10: FAST EXPONENTIATION - exponent ভাগ করো, অ্যারে নয়।
 *
 *   x^n = (x^(n/2))^2          যদি n জোড়
 *       = x * (x^(n/2))^2      যদি n বিজোড়           -> O(log n)টি গুণ
 * Iterative সংস্করণ: n-এর BIT ধরে চলো (binary exponentiation)।
 * একই ভাবনা MATRIX-এ কাজ করে: Fibonacci F(n)
 *   [F(n+1) F(n)  ]   [1 1]^n
 *   [F(n)   F(n-1)] = [1 0]
 * তাই F(10^18) mod 1e9+7-এ ~60টি matrix গুণ লাগে।
 * বাস্তব জীবন: RSA encryption (mod n বিশাল ঘাত), আর firmware-এ pow() আর
 * floating point ছাড়া integer ঘাত বের করা।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MOD 1000000007ULL
typedef unsigned long long u64;

u64 pow_rec(u64 x, u64 n, u64 m)
{
    if (n == 0) return 1 % m;
    u64 half = pow_rec(x, n / 2, m);                   /* একটি recursive call, দুবার পুনর্ব্যবহার */
    u64 r = half * half % m;
    return n % 2 ? r * (x % m) % m : r;
}

u64 pow_iter(u64 x, u64 n, u64 m)
{
    u64 r = 1 % m;
    x %= m;
    while (n) {
        if (n & 1) r = r * x % m;                      /* এই bit set: x^(2^k) গুণ করো */
        x = x * x % m;
        n >>= 1;
    }
    return r;
}

typedef struct { u64 a, b, c, d; } M2;                 /* [[a b] [c d]] */
static M2 mul(M2 x, M2 y)
{
    M2 r = {(x.a * y.a + x.b * y.c) % MOD, (x.a * y.b + x.b * y.d) % MOD,
            (x.c * y.a + x.d * y.c) % MOD, (x.c * y.b + x.d * y.d) % MOD};
    return r;
}
u64 fib(u64 n)
{
    M2 r = {1, 0, 0, 1}, base = {1, 1, 1, 0};
    while (n) { if (n & 1) r = mul(r, base); base = mul(base, base); n >>= 1; }
    return r.b;                                        /* F(n) */
}

int main(void)
{
    for (int it = 0; it < 2000; it++) {
        u64 x = (u64)rnd(0, 1 << 30), n = (u64)rnd(0, 200), m = (u64)rnd(1, 1 << 30), slow = 1 % m;
        for (u64 i = 0; i < n; i++) slow = slow * (x % m) % m;
        assert(pow_rec(x, n, m) == slow && pow_iter(x, n, m) == slow);
    }
    u64 f0 = 0, f1 = 1;
    for (int n = 0; n < 1000; n++) { assert(fib((u64)n) == f0); u64 t = (f0 + f1) % MOD; f0 = f1; f1 = t; }
    printf("2^1000000000 mod 1e9+7 = %llu\n", pow_iter(2, 1000000000ULL, MOD));
    printf("F(10^18) mod 1e9+7    = %llu\n", fib(1000000000000000000ULL));
    printf("fast power and matrix Fibonacci OK\n");
    return 0;
}
