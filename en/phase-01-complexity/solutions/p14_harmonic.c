/* Problem 14:
 *   for (i = 1; i <= n; i++)
 *       for (j = i; j <= n; j += i)    // visits multiples of i
 *           work();
 * Inner runs floor(n/i) times. Total = n/1 + n/2 + ... + n/n = n * H(n) ~ n ln n
 *   -> O(n log n)
 * (This loop structure computes, for example, the number of divisors of every
 *  number up to n in one sweep.)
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
        assert(ratio > 0.9 && ratio < 1.6);    /* stays near a constant -> Theta(n log n) */
    }
    printf("p14 OK\n");
    return 0;
}
