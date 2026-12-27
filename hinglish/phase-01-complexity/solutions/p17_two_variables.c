/* Problem 17: n rows aur m columns wali matrix.
 *   for (i = 0; i < n; i++)
 *       for (j = 0; j < m; j++)
 *           total += grid[i][j];
 * Jawab: O(n * m). O(n^2) MAT likho: n aur m swatantra sizes hain.
 * Agar n = 10 aur m = 10^6 to kaam 10^7 hai, n^2 = 100 ya m^2 = 10^12 ke aas-paas bhi nahi.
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
