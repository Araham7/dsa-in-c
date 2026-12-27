/* Problem 14:
 *   for (i = 1; i <= n; i++)
 *       for (j = i; j <= n; j += i)    // i ke multiples par jaata hai
 *           work();
 * Andar floor(n/i) baar chalta hai. Kul = n/1 + n/2 + ... + n/n = n * H(n) ~ n ln n
 *   -> O(n log n)
 * (Ye loop structure, jaise, n tak har number ke divisors ki sankhya
 *  ek hi baar mein nikaalta hai.)
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

long long count(int n)
{
    long long c = 0;
    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j += i) c++;
    return c;
}

int main(void)
{
    for (int n = 10; n <= 1000000; n *= 10) {
        long long c = count(n);
        double ratio = c / (n * log(n));
        printf("n=%8d count=%10lld  count/(n ln n)=%.3f\n", n, c, ratio);
        assert(ratio > 0.9 && ratio < 1.6);    /* ek constant ke paas rehta hai -> Theta(n log n) */
    }
    printf("p14 OK\n");
    return 0;
}
