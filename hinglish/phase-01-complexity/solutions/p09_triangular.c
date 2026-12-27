/* Problem 09:
 *   for (i = 0; i < n; i++)
 *       for (j = 0; j < i; j++)      // j < i, j < n nahi
 *           work();
 * Ginti: 0 + 1 + 2 + ... + (n-1) = n(n-1)/2 -> O(n^2)
 * (n^2 ka aadha bhi O(n^2) hai - constants hata diye jaate hain.)
 */
#include <stdio.h>
#include <assert.h>

long long count(int n)
{
    long long c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) c++;
    return c;
}

int main(void)
{
    for (int n = 1; n <= 3000; n += 37)
        assert(count(n) == (long long)n * (n - 1) / 2);
    printf("count(1000) = %lld = 1000*999/2\np09 OK\n", count(1000));
    return 0;
}
