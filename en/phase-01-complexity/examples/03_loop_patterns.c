/*
 * 03_loop_patterns.c
 * ------------------
 * Topic : The common loop shapes and their exact iteration counts.
 *         For each pattern we COUNT iterations and compare with the formula.
 *         Learn to recognise these shapes on sight.
 */

#include <stdio.h>
#include <math.h>

int main(void)
{
    int n = 1024;
    long long c;

    /* 1. Simple loop: n iterations -> O(n) */
    c = 0;
    for (int i = 0; i < n; i++) c++;
    printf("1. single loop            : %8lld  (formula n          = %d)\n", c, n);

    /* 2. Loop with step 2: n/2 iterations -> still O(n) (constants dropped) */
    c = 0;
    for (int i = 0; i < n; i += 2) c++;
    printf("2. step of 2              : %8lld  (formula n/2        = %d)\n", c, n / 2);

    /* 3. Two nested full loops: n*n -> O(n^2) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) c++;
    printf("3. nested n x n           : %8lld  (formula n^2        = %lld)\n", c, (long long)n * n);

    /* 4. Triangular: j starts at i -> n + (n-1) + ... + 1 = n(n+1)/2 -> O(n^2) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) c++;
    printf("4. triangular (j from i)  : %8lld  (formula n(n+1)/2   = %lld)\n", c, (long long)n * (n + 1) / 2);

    /* 5. Doubling: i = 1, 2, 4, ..., < n -> log2(n) iterations -> O(log n) */
    c = 0;
    for (int i = 1; i < n; i *= 2) c++;
    printf("5. i *= 2                 : %8lld  (formula log2 n     = %.0f)\n", c, log2(n));

    /* 6. Halving: same count as doubling -> O(log n) */
    c = 0;
    for (int i = n; i > 1; i /= 2) c++;
    printf("6. i /= 2                 : %8lld  (formula log2 n     = %.0f)\n", c, log2(n));

    /* 7. Outer n, inner log n -> O(n log n) */
    c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 1; j < n; j *= 2) c++;
    printf("7. n * (j *= 2)           : %8lld  (formula n log2 n   = %.0f)\n", c, n * log2(n));

    /* 8. Square-root loop: i*i <= n -> sqrt(n) iterations -> O(sqrt n) */
    c = 0;
    for (int i = 1; i * i <= n; i++) c++;
    printf("8. i*i <= n               : %8lld  (formula sqrt n     = %.0f)\n", c, sqrt(n));

    /* 9. Geometric: inner runs i times, i halves: n + n/2 + n/4 + ... < 2n -> O(n) !
          (Many people wrongly answer O(n log n) here.) */
    c = 0;
    for (int i = n; i >= 1; i /= 2)
        for (int j = 0; j < i; j++) c++;
    printf("9. inner i, i halves      : %8lld  (formula < 2n       = %d)\n", c, 2 * n);

    /* 10. Harmonic: j += i -> n/1 + n/2 + n/3 + ... + n/n ~ n ln n -> O(n log n) */
    c = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < n; j += i) c++;
    /* exact count is sum of ceil(n/i), a bit above n ln n but the SAME ORDER */
    printf("10. j += i (harmonic)     : %8lld  (order   n ln n     ~ %.0f)\n", c, n * log(n));

    /* 11. Independent sequential loops: n + n = 2n -> O(n), NOT O(n^2) */
    c = 0;
    for (int i = 0; i < n; i++) c++;
    for (int j = 0; j < n; j++) c++;
    printf("11. two loops one after   : %8lld  (formula 2n         = %d)\n", c, 2 * n);

    /* 12. Squaring: i = 2, 4, 16, 256, 65536 ... -> O(log log n) */
    long long big = 1LL << 32;     /* n = 2^32 so the pattern is visible */
    c = 0;
    for (long long i = 2; i < big; i = i * i) c++;
    printf("12. i = i*i (n = 2^32)    : %8lld  (formula log2 log2 n = %.0f)\n", c, log2(log2((double)big)));
    return 0;
}
