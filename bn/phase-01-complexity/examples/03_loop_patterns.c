/*
 * 03_loop_patterns.c
 * ------------------
 * বিষয় : সাধারণ লুপের গঠন আর তাদের সঠিক iteration গণনা।
 *         প্রতিটি প্যাটার্নে আমরা iteration গুনে সূত্রের সাথে মেলাই।
 *         এই গঠনগুলো দেখামাত্র চিনতে শেখো।
 */

#include <stdio.h>
#include <math.h>

int main(void)
{
    int n = 1024;
    long long c;

    /* 1. সরল লুপ: n iteration -> O(n) */
    c = 0;
    for (int i = 0; i < n; i++) c++;
    printf("1. single loop            : %8lld  (formula n          = %d)\n", c, n);

    /* 2. ধাপ 2-এর লুপ: n/2 iteration -> তবুও O(n) (ধ্রুবক বাদ) */
    c = 0;
    for (int i = 0; i < n; i += 2) c++;
    printf("2. step of 2              : %8lld  (formula n/2        = %d)\n", c, n / 2);

    /* 3. দুটি নেস্টেড পূর্ণ লুপ: n*n -> O(n^2) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) c++;
    printf("3. nested n x n           : %8lld  (formula n^2        = %lld)\n", c, (long long)n * n);

    /* 4. ত্রিভুজীয়: j শুরু i থেকে -> n + (n-1) + ... + 1 = n(n+1)/2 -> O(n^2) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) c++;
    printf("4. triangular (j from i)  : %8lld  (formula n(n+1)/2   = %lld)\n", c, (long long)n * (n + 1) / 2);

    /* 5. দ্বিগুণ: i = 1, 2, 4, ..., < n -> log2(n) iteration -> O(log n) */
    c = 0;
    for (int i = 1; i < n; i *= 2) c++;
    printf("5. i *= 2                 : %8lld  (formula log2 n     = %.0f)\n", c, log2(n));

    /* 6. অর্ধেক: দ্বিগুণের সমান গণনা -> O(log n) */
    c = 0;
    for (int i = n; i > 1; i /= 2) c++;
    printf("6. i /= 2                 : %8lld  (formula log2 n     = %.0f)\n", c, log2(n));

    /* 7. বাইরে n, ভেতরে log n -> O(n log n) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 1; j < n; j *= 2) c++;
    printf("7. n * (j *= 2)           : %8lld  (formula n log2 n   = %.0f)\n", c, n * log2(n));

    /* 8. বর্গমূল লুপ: i*i <= n -> sqrt(n) iteration -> O(sqrt n) */
    c = 0;
    for (int i = 1; i * i <= n; i++) c++;
    printf("8. i*i <= n               : %8lld  (formula sqrt n     = %.0f)\n", c, sqrt(n));

    /* 9. গুণোত্তর: ভেতরে i বার চলে, i অর্ধেক হয়: n + n/2 + n/4 + ... < 2n -> O(n) !
          (অনেকে এখানে ভুল করে O(n log n) বলে।) */
    c = 0;
    for (int i = n; i >= 1; i /= 2)
        for (int j = 0; j < i; j++) c++;
    printf("9. inner i, i halves      : %8lld  (formula < 2n       = %d)\n", c, 2 * n);

    /* 10. হারমোনিক: j += i -> n/1 + n/2 + n/3 + ... + n/n ~ n ln n -> O(n log n) */
    c = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < n; j += i) c++;
    /* সঠিক গণনা ceil(n/i)-এর যোগফল, n ln n-এর একটু ওপরে কিন্তু একই ক্রমের */
    printf("10. j += i (harmonic)     : %8lld  (order   n ln n     ~ %.0f)\n", c, n * log(n));

    /* 11. স্বাধীন পরপর লুপ: n + n = 2n -> O(n), O(n^2) নয় */
    c = 0;
    for (int i = 0; i < n; i++) c++;
    for (int j = 0; j < n; j++) c++;
    printf("11. two loops one after   : %8lld  (formula 2n         = %d)\n", c, 2 * n);

    /* 12. বর্গ করা: i = 2, 4, 16, 256, 65536 ... -> O(log log n) */
    long long big = 1LL << 32;     /* n = 2^32 যাতে প্যাটার্ন দেখা যায় */
    c = 0;
    for (long long i = 2; i < big; i = i * i) c++;
    printf("12. i = i*i (n = 2^32)    : %8lld  (formula log2 log2 n = %.0f)\n", c, log2(log2((double)big)));
    return 0;
}
