/* Problem 17: A matrix with n rows and m columns.
 *   for (i = 0; i < n; i++)
 *       for (j = 0; j < m; j++)
 *           total += grid[i][j];
 * Answer: O(n * m). Do NOT write O(n^2): n and m are independent sizes.
 * If n = 10 and m = 10^6 the work is 10^7, nowhere near n^2 = 100 or m^2 = 10^12.
 */
#include <stdio.h>
#include <assert.h>

long long count(int n, int m)
{
    long long c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) c++;
    return c;
}

int main(void)
{
    assert(count(10, 1000000) == 10000000LL);
    assert(count(300, 7) == 2100);
    printf("p17 OK\n");
    return 0;
}
