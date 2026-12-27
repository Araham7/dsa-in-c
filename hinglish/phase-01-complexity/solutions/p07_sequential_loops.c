/* Problem 07:
 *   for (i = 0; i < n; i++) work();
 *   for (j = 0; j < m; j++) work();
 * Jawab: n + m iterations -> O(n + m). (Ek ke baad ek loops JODTE hain, guna nahi hote.)
 */
#include <stdio.h>
#include <assert.h>

long long count(int n, int m)
{
    long long c = 0;
    for (int i = 0; i < n; i++) c++;
    for (int j = 0; j < m; j++) c++;
    return c;
}

int main(void)
{
    assert(count(100, 50) == 150);
    assert(count(1000, 1000) == 2000);     /* 2n, n^2 NAHI */
    printf("p07 OK\n");
    return 0;
}
