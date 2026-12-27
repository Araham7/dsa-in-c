/* प्रश्न 15: Goldbach: 2 से बड़ी हर सम n दो अभाज्यों का योग है (10^18 से बहुत आगे
 *             तक जाँचा, कभी सिद्ध नहीं)। हर सम n <= N के लिए, सबसे छोटे p वाली
 *             जोड़ी p + q = n खोजें।
 * तरीका: एक बार sieve, फिर हर n के लिए p = 2, 3, 5 ... आज़माएँ जब तक n - p अभाज्य न हो।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main(void)
{
    int N = 1000000;
    char *comp = calloc(N + 1, 1);
    if (!comp) return 1;
    comp[0] = comp[1] = 1;
    for (long long p = 2; p * p <= N; p++)
        if (!comp[p]) for (long long m = p * p; m <= N; m += p) comp[m] = 1;

    int worst_p = 0, worst_n = 0;
    for (int n = 4; n <= N; n += 2) {
        int p = 2;
        while (comp[p] || comp[n - p]) p++;      /* हमेशा ख़त्म होता है (यहाँ Goldbach सही है) */
        assert(!comp[p] && !comp[n - p] && p + (n - p) == n);
        if (p > worst_p) { worst_p = p; worst_n = n; }
        if (n == 28) assert(p == 5);             /* 28 = 5 + 23 */
    }
    printf("all even n <= %d verified; hardest: %d = %d + %d\n", N, worst_n, worst_p, worst_n - worst_p);
    free(comp);
    printf("p15 OK\n");
    return 0;
}
