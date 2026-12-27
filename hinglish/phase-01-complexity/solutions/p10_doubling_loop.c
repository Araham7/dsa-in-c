/* Problem 10:
 *   for (i = 1; i < n; i *= 2) work();
 * k steps ke baad i = 2^k; tab rukta hai jab 2^k >= n -> k = ceil(log2 n) -> O(log n)
 * Variant: for (i = 1; i < n; i *= 3) -> ceil(log3 n), phir bhi O(log n).
 */
#include <stdio.h>
#include <assert.h>

int count_mult(long long n, int factor)
{
    int c = 0;
    for (long long i = 1; i < n; i *= factor) c++;
    return c;
}

int ceil_log(long long n, int base)        /* sabse chhota k jahan base^k >= n */
{
    int k = 0;
    long long p = 1;
    while (p < n) { p *= base; k++; }
    return k;
}

int main(void)
{
    for (long long n = 2; n <= 1000000000LL; n = n * 7 + 3) {
        assert(count_mult(n, 2) == ceil_log(n, 2));
        assert(count_mult(n, 3) == ceil_log(n, 3));
    }
    printf("n = 1e9: i*=2 runs %d times, i*=3 runs %d times\n",
           count_mult(1000000000LL, 2), count_mult(1000000000LL, 3));
    printf("p10 OK\n");
    return 0;
}
