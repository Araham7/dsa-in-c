/* Problem 10: Sieve se n tak ke saare primes ki list return karo.
 *             Ye bhi return karo ki kitne hain. pi(100) = 25, pi(10^6) = 78498.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/* primes ka malloc kiya array return karta hai, ginti *k mein (caller free karta hai) */
int *primes_upto(int n, int *k)
{
    *k = 0;
    if (n < 2) return NULL;
    char *comp = calloc(n + 1, 1);
    int *out = malloc((n / 2 + 2) * sizeof *out);  /* zyada se zyada ~n/2 primes */
    if (!comp || !out) { free(comp); free(out); return NULL; }
    for (long long p = 2; p <= n; p++) {
        if (comp[p]) continue;
        out[(*k)++] = (int)p;
        for (long long m = p * p; m <= n; m += p) comp[m] = 1;
    }
    free(comp);
    return out;
}

int main(void)
{
    int k;
    int *p = primes_upto(100, &k);
    assert(k == 25 && p[0] == 2 && p[24] == 97);
    for (int i = 0; i < k; i++) printf("%d ", p[i]);
    printf("\n");
    free(p);

    p = primes_upto(1000000, &k);
    assert(k == 78498 && p[k - 1] == 999983);
    free(p);
    assert(primes_upto(1, &k) == NULL && k == 0);
    printf("p10 OK\n");
    return 0;
}
