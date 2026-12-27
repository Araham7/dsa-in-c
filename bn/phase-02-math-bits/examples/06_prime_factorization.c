/*
 * 06_prime_factorization.c
 * ------------------------
 * বিষয় : n-কে মৌলিকে ভাঙা:  360 = 2^3 * 3^2 * 5
 *
 * পদ্ধতি 1 (trial division, O(sqrt n)):
 *   d = 2, 3, 4, ...-এর জন্য যতক্ষণ d*d <= n:
 *       যতক্ষণ d n-কে ভাগ করে: d লিখে রাখো, n /= d
 *   শেষে n > 1 হলে বাকি n নিজেই মৌলিক।
 *   (যৌগিক d কখনো ভাগ করে না: তার মৌলিক উৎপাদক আগেই সরানো।)
 *
 * পদ্ধতি 2 (smallest-prime-factor sieve): সব x <= N-এর জন্য spf[x] আগে থেকে
 *   O(N log log N)-এ বের করো; তারপর যেকোনো x <= N-কে O(log x)-এ বারবার
 *   spf[x] দিয়ে ভাগ করে উৎপাদকে ভাঙো। অনেক সংখ্যা ভাঙতে হলে সবচেয়ে ভালো।
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void factorize(long long n)
{
    printf("%lld =", n);
    int first = 1;
    for (long long d = 2; d * d <= n; d++) {
        int e = 0;
        while (n % d == 0) { n /= d; e++; }
        if (e > 0) {
            printf("%s %lld^%d", first ? "" : " *", d, e);
            first = 0;
        }
    }
    if (n > 1) printf("%s %lld^1", first ? "" : " *", n);   /* বাকি মৌলিক */
    printf("\n");
}

int *build_spf(int N)
{
    int *spf = malloc((N + 1) * sizeof *spf);
    if (!spf) return NULL;
    for (int i = 0; i <= N; i++) spf[i] = i;           /* মৌলিক ধরে নাও */
    for (long long p = 2; p * p <= N; p++)
        if (spf[p] == p)                               /* p মৌলিক */
            for (long long m = p * p; m <= N; m += p)
                if (spf[m] == m) spf[m] = (int)p;      /* m-এ পৌঁছানো প্রথম (সবচেয়ে ছোট) মৌলিক */
    return spf;
}

void factorize_spf(int x, const int *spf)
{
    printf("%d =", x);
    while (x > 1) {
        printf(" %d", spf[x]);
        x /= spf[x];                                   /* O(log x) ধাপ */
    }
    printf("\n");
}

int main(void)
{
    factorize(360);
    factorize(97);
    factorize(1000000007LL * 3);
    factorize(600851475143LL);

    int *spf = build_spf(100000);
    if (!spf) return 1;
    factorize_spf(360, spf);
    factorize_spf(99991, spf);
    factorize_spf(65536, spf);
    assert(spf[91] == 7 && spf[97] == 97);
    free(spf);
    return 0;
}
