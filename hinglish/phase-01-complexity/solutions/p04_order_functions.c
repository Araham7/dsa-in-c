/* Problem 04: In functions ko sabse dheeme se sabse tez badhne wale tak lagao:
 *   n log n, n^1.5, 2^n, log^2 n, sqrt n, n!, n, log n, n^2, 1, n^n, 3^n, log log n
 *
 * n! jaise numbers jaldi overflow hote hain, isliye hum ek bade n par unke NATURAL LOGS compare karte hain
 * (ln badhta hua hai, isliye kram bana rehta hai). lgamma(n+1) = ln(n!).
 * Apekshit kram:
 *   1 < log log n < log n < log^2 n < sqrt n < n < n log n < n^1.5 < n^2 < 2^n < 3^n < n! < n^n
 * Note: CHHOTE n par kram alag ho sakta hai (jaise n ~ 65536 tak log^2 n > sqrt n).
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
    double n = 1e9;                       /* asymptotic kram ke liye kaafi bada */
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
