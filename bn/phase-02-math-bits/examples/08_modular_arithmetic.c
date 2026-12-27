/*
 * 08_modular_arithmetic.c
 * -----------------------
 * বিষয় : "mod m" পাটিগণিত - ভাগশেষ নিয়ে সংখ্যা ছোট রাখা।
 *
 * কেন: "কত উপায়"-এর মতো উত্তর বিশাল হয়, তাই সমস্যা
 * উত্তর চায় 1e9+7-এর মতো মৌলিকের modulo-তে। এই নিয়ম প্রতি ধাপে ছোট করতে দেয়:
 *   (a + b) % m = ((a % m) + (b % m)) % m
 *   (a - b) % m = ((a % m) - (b % m) + m) % m      <- +m ঋণাত্মক ঠিক করে
 *   (a * b) % m = ((a % m) * (b % m)) % m
 *   (a / b) % m (a % m) / (b % m) নয়  -> মডুলার বিপরীত লাগে (পরের উদাহরণ)
 *
 * C-তে % ঋণাত্মক ফল দিতে পারে: -7 % 3 == -1 (চিহ্ন ভাজ্যের)।
 */

#include <stdio.h>
#include <assert.h>

#define MOD 1000000007LL

long long mod_norm(long long a, long long m)    /* সবসময় [0, m)-এ */
{
    long long r = a % m;
    return r < 0 ? r + m : r;
}

long long add_mod(long long a, long long b) { return (a % MOD + b % MOD) % MOD; }
long long sub_mod(long long a, long long b) { return ((a % MOD - b % MOD) % MOD + MOD) % MOD; }
long long mul_mod(long long a, long long b) { return (a % MOD) * (b % MOD) % MOD; }
/* mul_mod নিরাপদ কারণ দুটো উৎপাদকই < 1e9+7, গুণফল < ~1e18 < 9.2e18 */

int main(void)
{
    printf("-7 %% 3 in C          = %lld\n", -7LL % 3);
    printf("mod_norm(-7, 3)      = %lld\n", mod_norm(-7, 3));

    /* 100-এর ফ্যাক্টোরিয়াল mod 1e9+7: প্রতিটি গুণের পর ছোট করো */
    long long f = 1;
    for (int i = 1; i <= 100; i++) f = mul_mod(f, i);
    printf("100! mod 1e9+7       = %lld\n", f);
    assert(f == 437918130);

    /* বারবার দ্বিগুণ করে 2^100 mod 1e9+7 */
    long long p = 1;
    for (int i = 0; i < 100; i++) p = add_mod(p, p);
    printf("2^100 mod 1e9+7      = %lld\n", p);

    printf("sub_mod(3, 10)       = %lld (not negative)\n", sub_mod(3, 10));
    assert(sub_mod(3, 10) == MOD - 7);

    /* ঘড়ির উপমা: ঘণ্টা mod 12 */
    int now = 10, add = 5;
    printf("10 o'clock + 5 hours = %d o'clock\n", (now + add) % 12);

    /* 1..n-এর যোগফল mod MOD যেখানে n বিশাল: সূত্র ব্যবহার করো, ভাগে সাবধান */
    long long n = 1000000000000LL;               /* 10^12 */
    long long a = n % MOD, b = (n + 1) % MOD;
    /* n(n+1)/2: n, n+1-এর একটি জোড় -> ছোট করার আগে সেটাকেই ভাগ করো */
    long long s = (n % 2 == 0) ? mul_mod((n / 2) % MOD, b) : mul_mod(a, ((n + 1) / 2) % MOD);
    printf("1+2+...+10^12 mod p  = %lld\n", s);
    return 0;
}
