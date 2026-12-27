/*
 * 13_prime_check_sqrt.c
 * ---------------------
 * বিষয় : O(n) বনাম O(sqrt n)। n মৌলিক কিনা যাচাই।
 *
 * বোধ: যদি n = a * b যেখানে a <= b, তবে a <= sqrt(n)। তাই sqrt(n) পর্যন্ত
 * কোনো ভাজক না থাকলে আর কোথাও নেই। লুপ শর্ত: i * i <= n।
 *
 * গুরুত্বপূর্ণ: এখানে জটিলতা মাপা হয় মান n-এ। n ~ 10^12-এ
 * sqrt(n) = 10^6 ধাপ (দ্রুত), অথচ n ধাপে ~15 মিনিট লাগত।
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
    for (long long i = 2; i * i <= n; i++) {  /* i*i ধীর sqrt() আর float ত্রুটি এড়ায় */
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
    /* একটি বড় সংখ্যা: শুধু দ্রুত সংস্করণই ব্যবহারযোগ্য */
    divs = 0;
    long long big = 1000000000039LL;           /* 10^12-এর কাছে একটি মৌলিক */
    printf("\nis_prime_fast(%lld) = %d using %lld divisions\n", big, is_prime_fast(big), divs);
    return 0;
}
