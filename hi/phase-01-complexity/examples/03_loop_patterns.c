/*
 * 03_loop_patterns.c
 * ------------------
 * विषय : सामान्य लूप आकार और उनकी सटीक iteration गिनती।
 *         हर पैटर्न के लिए हम iterations गिनते हैं और सूत्र से मिलाते हैं।
 *         इन आकारों को देखते ही पहचानना सीखें।
 */

#include <stdio.h>
#include <math.h>

int main(void)
{
    int n = 1024;
    long long c;

    /* 1. सरल लूप: n iterations -> O(n) */
    c = 0;
    for (int i = 0; i < n; i++) c++;
    printf("1. single loop            : %8lld  (formula n          = %d)\n", c, n);

    /* 2. Step 2 वाला लूप: n/2 iterations -> फिर भी O(n) (स्थिरांक हटे) */
    c = 0;
    for (int i = 0; i < n; i += 2) c++;
    printf("2. step of 2              : %8lld  (formula n/2        = %d)\n", c, n / 2);

    /* 3. दो नेस्टेड पूरे लूप: n*n -> O(n^2) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) c++;
    printf("3. nested n x n           : %8lld  (formula n^2        = %lld)\n", c, (long long)n * n);

    /* 4. त्रिकोणीय: j i से शुरू -> n + (n-1) + ... + 1 = n(n+1)/2 -> O(n^2) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) c++;
    printf("4. triangular (j from i)  : %8lld  (formula n(n+1)/2   = %lld)\n", c, (long long)n * (n + 1) / 2);

    /* 5. दोगुना: i = 1, 2, 4, ..., < n -> log2(n) iterations -> O(log n) */
    c = 0;
    for (int i = 1; i < n; i *= 2) c++;
    printf("5. i *= 2                 : %8lld  (formula log2 n     = %.0f)\n", c, log2(n));

    /* 6. आधा करना: दोगुने जितनी ही गिनती -> O(log n) */
    c = 0;
    for (int i = n; i > 1; i /= 2) c++;
    printf("6. i /= 2                 : %8lld  (formula log2 n     = %.0f)\n", c, log2(n));

    /* 7. बाहर n, अंदर log n -> O(n log n) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 1; j < n; j *= 2) c++;
    printf("7. n * (j *= 2)           : %8lld  (formula n log2 n   = %.0f)\n", c, n * log2(n));

    /* 8. वर्गमूल लूप: i*i <= n -> sqrt(n) iterations -> O(sqrt n) */
    c = 0;
    for (int i = 1; i * i <= n; i++) c++;
    printf("8. i*i <= n               : %8lld  (formula sqrt n     = %.0f)\n", c, sqrt(n));

    /* 9. गुणोत्तर: अंदर i बार चलता है, i आधा होता है: n + n/2 + n/4 + ... < 2n -> O(n) !
          (बहुत लोग यहाँ ग़लती से O(n log n) उत्तर देते हैं।) */
    c = 0;
    for (int i = n; i >= 1; i /= 2)
        for (int j = 0; j < i; j++) c++;
    printf("9. inner i, i halves      : %8lld  (formula < 2n       = %d)\n", c, 2 * n);

    /* 10. हार्मोनिक: j += i -> n/1 + n/2 + n/3 + ... + n/n ~ n ln n -> O(n log n) */
    c = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < n; j += i) c++;
    /* सटीक गिनती ceil(n/i) का योग है, n ln n से थोड़ा ऊपर पर उसी क्रम का */
    printf("10. j += i (harmonic)     : %8lld  (order   n ln n     ~ %.0f)\n", c, n * log(n));

    /* 11. स्वतंत्र एक के बाद एक लूप: n + n = 2n -> O(n), O(n^2) नहीं */
    c = 0;
    for (int i = 0; i < n; i++) c++;
    for (int j = 0; j < n; j++) c++;
    printf("11. two loops one after   : %8lld  (formula 2n         = %d)\n", c, 2 * n);

    /* 12. वर्ग करना: i = 2, 4, 16, 256, 65536 ... -> O(log log n) */
    long long big = 1LL << 32;     /* n = 2^32 ताकि पैटर्न दिखे */
    c = 0;
    for (long long i = 2; i < big; i = i * i) c++;
    printf("12. i = i*i (n = 2^32)    : %8lld  (formula log2 log2 n = %.0f)\n", c, log2(log2((double)big)));
    return 0;
}
