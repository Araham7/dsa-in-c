/* Problem 34: Count primes <= N three ways and compare the work.
 *   (a) test every k with divisors 2..k-1          ~ O(N^2) worst
 *   (b) test every k with divisors up to sqrt(k)   O(N sqrt N)
 *   (c) Sieve of Eratosthenes                      O(N log log N)   (Phase 2)
 *       cross out multiples of each prime p starting from p*p.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static long long work;

int count_naive(int N)
{
    int c = 0;
    for (int k = 2; k <= N; k++) {
        int prime = 1;
        for (int d = 2; d < k; d++) { work++; if (k % d == 0) { prime = 0; break; } }
        c += prime;
    }
    return c;
}

int count_sqrt(int N)
{
    int c = 0;
    for (int k = 2; k <= N; k++) {
        int prime = 1;
        for (int d = 2; d * d <= k; d++) { work++; if (k % d == 0) { prime = 0; break; } }
        c += prime;
    }
    return c;
}

int count_sieve(int N)
{
    char *composite = calloc(N + 1, 1);
    if (!composite) return -1;
    int c = 0;
    for (long long p = 2; p <= N; p++) {
        if (composite[p]) continue;
        c++;
        for (long long m = p * p; m <= N; m += p) { work++; composite[m] = 1; }
    }
    free(composite);
    return c;
}

int main(void)
{
    int N = 20000;
    long long w1, w2, w3;
    work = 0; int a = count_naive(N); w1 = work;
    work = 0; int b = count_sqrt(N);  w2 = work;
    work = 0; int c = count_sieve(N); w3 = work;
    assert(a == 2262 && b == 2262 && c == 2262);     /* pi(20000) = 2262 */
    printf("primes <= %d: %d\n", N, a);
    printf("naive : %10lld steps\nsqrt  : %10lld steps\nsieve : %10lld steps\n", w1, w2, w3);
    assert(w3 < w2 && w2 < w1);
    printf("p34 OK\n");
    return 0;
}
