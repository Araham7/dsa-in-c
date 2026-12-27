/* সমস্যা 04: এই ফাংশনগুলো সবচেয়ে ধীর থেকে সবচেয়ে দ্রুত বৃদ্ধি অনুযায়ী সাজাও:
 *   n log n, n^1.5, 2^n, log^2 n, sqrt n, n!, n, log n, n^2, 1, n^n, 3^n, log log n
 *
 * n!-এর মতো সংখ্যা দ্রুত ওভারফ্লো করে, তাই আমরা বড় n-এ তাদের স্বাভাবিক লগ তুলনা করি
 * (ln বর্ধমান, তাই ক্রম বজায় থাকে)। lgamma(n+1) = ln(n!)।
 * প্রত্যাশিত ক্রম:
 *   1 < log log n < log n < log^2 n < sqrt n < n < n log n < n^1.5 < n^2 < 2^n < 3^n < n! < n^n
 * লক্ষ করো: ছোট n-এ ক্রম আলাদা হতে পারে (যেমন n ~ 65536 পর্যন্ত log^2 n > sqrt n)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>

typedef struct { const char *name; double ln_value; } Fn;

static int cmp(const void *a, const void *b)
{
    double x = ((const Fn *)a)->ln_value, y = ((const Fn *)b)->ln_value;
    return (x > y) - (x < y);
}

int main(void)
{
    double n = 1e9;                       /* অ্যাসিম্পটোটিক ক্রমের জন্য যথেষ্ট বড় */
    double L = log2(n);
    Fn f[] = {
        {"n log n",   log(n) + log(L)},
        {"n^1.5",     1.5 * log(n)},
        {"2^n",       n * log(2)},
        {"log^2 n",   2 * log(L)},
        {"sqrt n",    0.5 * log(n)},
        {"n!",        lgamma(n + 1)},
        {"n",         log(n)},
        {"log n",     log(L)},
        {"n^2",       2 * log(n)},
        {"1",         0.0},
        {"n^n",       n * log(n)},
        {"3^n",       n * log(3)},
        {"log log n", log(log2(L))},
    };
    int k = sizeof f / sizeof f[0];
    qsort(f, k, sizeof f[0], cmp);

    const char *expected[] = {"1", "log log n", "log n", "log^2 n", "sqrt n", "n",
                              "n log n", "n^1.5", "n^2", "2^n", "3^n", "n!", "n^n"};
    for (int i = 0; i < k; i++) {
        printf("%2d. %s\n", i + 1, f[i].name);
        assert(strcmp(f[i].name, expected[i]) == 0);
    }
    printf("p04 OK\n");
    return 0;
}
