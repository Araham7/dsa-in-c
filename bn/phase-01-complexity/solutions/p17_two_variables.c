/* সমস্যা 17: n সারি আর m কলামের ম্যাট্রিক্স।
 *   for (i = 0; i < n; i++)
 *       for (j = 0; j < m; j++)
 *           total += grid[i][j];
 * উত্তর: O(n * m)। O(n^2) লিখো না: n আর m স্বাধীন আকার।
 * যদি n = 10 আর m = 10^6, কাজ 10^7, n^2 = 100 বা m^2 = 10^12-এর ধারেকাছেও নয়।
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
