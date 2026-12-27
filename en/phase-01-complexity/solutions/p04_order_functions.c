/* Problem 04: Order these functions from slowest-growing to fastest-growing:
 *   n log n, n^1.5, 2^n, log^2 n, sqrt n, n!, n, log n, n^2, 1, n^n, 3^n, log log n
 *
 * Numbers like n! overflow quickly, so we compare their NATURAL LOGS at a large n
 * (ln is increasing, so the order is preserved). lgamma(n+1) = ln(n!).
 * Expected order:
 *   1 < log log n < log n < log^2 n < sqrt n < n < n log n < n^1.5 < n^2 < 2^n < 3^n < n! < n^n
 * Note: at SMALL n the order can be different (e.g. log^2 n > sqrt n until n ~ 65536).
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
    double n = 1e9;                       /* large enough for the asymptotic order */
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
