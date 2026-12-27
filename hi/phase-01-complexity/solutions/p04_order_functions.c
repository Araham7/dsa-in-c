/* प्रश्न 04: इन फ़ंक्शनों को सबसे धीमे से सबसे तेज़ बढ़ने वाले तक लगाएँ:
 *   n log n, n^1.5, 2^n, log^2 n, sqrt n, n!, n, log n, n^2, 1, n^n, 3^n, log log n
 *
 * n! जैसी संख्याएँ जल्दी ओवरफ़्लो होती हैं, इसलिए हम एक बड़े n पर उनके प्राकृतिक लॉग की तुलना करते हैं
 * (ln बढ़ता हुआ है, इसलिए क्रम बना रहता है)। lgamma(n+1) = ln(n!)।
 * अपेक्षित क्रम:
 *   1 < log log n < log n < log^2 n < sqrt n < n < n log n < n^1.5 < n^2 < 2^n < 3^n < n! < n^n
 * ध्यान दें: छोटे n पर क्रम अलग हो सकता है (जैसे n ~ 65536 तक log^2 n > sqrt n)।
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
    double n = 1e9;                       /* असिम्प्टोटिक क्रम के लिए पर्याप्त बड़ा */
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
