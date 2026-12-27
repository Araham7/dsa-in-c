/*
 * 10_combinatorics.c
 * ------------------
 * বিষয় : গণনা: ফ্যাক্টোরিয়াল, বিন্যাস nPr, সমাবেশ nCr।
 *
 *   n!   = 1*2*...*n             (n বস্তু সাজানোর উপায়)
 *   nPr  = n! / (n-r)!            (n থেকে r-এর ক্রমযুক্ত বাছাই)
 *   nCr  = n! / (r! (n-r)!)       (n থেকে r-এর ক্রমহীন বাছাই)
 *
 * nCr বের করার তিন উপায়:
 *   1. প্যাসকেলের ত্রিভুজ C(n,r) = C(n-1,r-1) + C(n-1,r)     O(n^2) টেবিল, ভাগ নেই
 *   2. গুণনমূলক         C(n,r) = prod_{i=1..r} (n-r+i)/i    সঠিক, ওভারফ্লো-নিরাপদ ক্রম
 *   3. মৌলিক p-এর modulo n! * inv(r!) * inv((n-r)!) mod p     O(n) আগে থেকে, O(1) প্রশ্ন
 */

#include <stdio.h>
#include <assert.h>

#define MOD 1000000007LL
#define MAXN 1000000

long long power_mod(long long b, long long e, long long m)
{
    long long r = 1;
    b %= m;
    while (e) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; }
    return r;
}

/* 1. Pascal */
long long C_table[61][61];
void build_pascal(void)
{
    for (int n = 0; n <= 60; n++) {
        C_table[n][0] = C_table[n][n] = 1;
        for (int r = 1; r < n; r++)
            C_table[n][r] = C_table[n - 1][r - 1] + C_table[n - 1][r];
    }
}

/* 2. গুণনমূলক: ধাপ i-এর পর মান C(n-r+i, i), সবসময় পূর্ণসংখ্যা */
long long nCr_exact(int n, int r)
{
    if (r < 0 || r > n) return 0;
    if (r > n - r) r = n - r;               /* C(n,r) = C(n,n-r): কম ধাপ */
    long long res = 1;
    for (int i = 1; i <= r; i++)
        res = res * (n - r + i) / i;        /* প্রতি ধাপে নিখুঁত ভাগ হয় */
    return res;
}

/* 3. আগে থেকে বের করা ফ্যাক্টোরিয়ালসহ mod মৌলিক */
static long long fact[MAXN + 1], inv_fact[MAXN + 1];
void build_factorials(void)
{
    fact[0] = 1;
    for (int i = 1; i <= MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[MAXN] = power_mod(fact[MAXN], MOD - 2, MOD);     /* একটি বিপরীত ... */
    for (int i = MAXN; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * i % MOD;   /* ... তারপর নিচে নামো */
}
long long nCr_mod(int n, int r)
{
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}

int main(void)
{
    build_pascal();
    printf("Pascal rows 0-6:\n");
    for (int n = 0; n <= 6; n++) {
        for (int r = 0; r <= n; r++) printf("%3lld", C_table[n][r]);
        printf("\n");
    }

    printf("C(10,3)  = %lld\n", nCr_exact(10, 3));
    printf("C(60,30) = %lld\n", nCr_exact(60, 30));
    assert(nCr_exact(60, 30) == C_table[60][30]);

    build_factorials();
    printf("C(10^6, 5*10^5) mod p = %lld\n", nCr_mod(1000000, 500000));
    assert(nCr_mod(60, 30) == C_table[60][30] % MOD);

    /* nPr আর কয়েকটি চিরাচরিত গণনা */
    printf("5P3 = %lld (ordered podium from 5 runners)\n", fact[5] / fact[2]);
    printf("subsets of 10 items = 2^10 = %d = sum of row 10 of Pascal\n", 1 << 10);
    long long catalan5 = nCr_exact(10, 5) / 6;   /* Catalan(n) = C(2n,n)/(n+1) */
    printf("Catalan(5) = %lld (e.g. balanced bracket strings with 5 pairs)\n", catalan5);
    return 0;
}
