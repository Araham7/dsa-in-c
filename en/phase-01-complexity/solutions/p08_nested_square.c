/* Problem 08:
 *   for (i = 0; i < n; i++)
 *       for (j = 0; j < n; j++)
 *           sum += i * j;
 * Answer: n * n iterations -> O(n^2). Doubling n multiplies work by 4.
 */
#include <stdio.h>
#include <assert.h>

long long count(int n)
{
    long long c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) c++;
    return c;
}

int main(void)
{
    for (int n = 10; n <= 2000; n *= 2) {
        assert(count(n) == (long long)n * n);
        assert(count(2 * n) == 4 * count(n));
    }
    printf("p08 OK\n");
    return 0;
}
