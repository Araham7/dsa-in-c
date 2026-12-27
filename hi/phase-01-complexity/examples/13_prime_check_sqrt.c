/*
 * 13_prime_check_sqrt.c
 * ---------------------
 * विषय : O(n) बनाम O(sqrt n)। जाँचना कि n अभाज्य है या नहीं।
 *
 * समझ: अगर n = a * b जहाँ a <= b, तो a <= sqrt(n)। इसलिए अगर sqrt(n) तक
 * कोई भाजक नहीं, तो बिल्कुल नहीं। लूप शर्त: i * i <= n।
 *
 * ज़रूरी: यहाँ जटिलता मान n में मापी जाती है। n ~ 10^12 के लिए,
 * sqrt(n) = 10^6 चरण (तेज़) जबकि n चरण ~15 मिनट लेते।
 */

#include <stdio.h>
#include <assert.h>

static long long divs;

int is_prime_slow(long long n)               /* O(n) */
{
    if (n < 2) return 0;
    for (long long i = 2; i < n; i++) {
        divs++;
        if (n % i == 0) return 0;
    }
    return 1;
}

int is_prime_fast(long long n)               /* O(sqrt n) */
{
    if (n < 2) return 0;
    for (long long i = 2; i * i <= n; i++) {  /* i*i धीमे sqrt() और float त्रुटियों से बचाता है */
        divs++;
        if (n % i == 0) return 0;
    }
    return 1;
}

int main(void)
{
    long long primes[] = {97, 9973, 999983, 99999989};
    printf("%12s %16s %14s\n", "prime n", "slow divisions", "fast divisions");
    for (int k = 0; k < 4; k++) {
        long long n = primes[k], s, f;
        divs = 0; assert(is_prime_slow(n)); s = divs;
        divs = 0; assert(is_prime_fast(n)); f = divs;
        printf("%12lld %16lld %14lld\n", n, s, f);
    }
    /* एक बड़ी संख्या: सिर्फ़ तेज़ संस्करण व्यावहारिक है */
    divs = 0;
    long long big = 1000000000039LL;           /* 10^12 के पास एक अभाज्य */
    printf("\nis_prime_fast(%lld) = %d using %lld divisions\n", big, is_prime_fast(big), divs);
    return 0;
}
