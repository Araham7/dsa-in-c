/* Problem 15:
 *   for (i = 0; i < n; i++)
 *     for (j = i + 1; j < n; j++)
 *       for (k = j + 1; k < n; k++)
 *         work();
 * Triples i < j < k ginta hai = C(n, 3) = n(n-1)(n-2)/6 -> O(n^3)
 */
#include <stdio.h>
#include <assert.h>

long long count(int n)
{
    long long c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            for (int k = j + 1; k < n; k++) c++;
    return c;
}

int main(void)
{
    for (int n = 0; n <= 300; n += 13)
        assert(count(n) == (long long)n * (n - 1) * (n - 2) / 6);
    printf("p15 OK\n");
    return 0;
}
