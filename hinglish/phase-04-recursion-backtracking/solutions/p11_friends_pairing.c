/* Problem 11: n dost; har ek akela rehta hai ya theek ek doosre ke saath jodi banata hai.
 *             Vyavasthaayein gino.
 *   Dost n ya to akela rehta hai          -> f(n - 1)
 *   ya n-1 doosron mein se ek ke saath jodi -> (n - 1) * f(n - 2)
 *   f(n) = f(n-1) + (n-1) f(n-2), f(0) = f(1) = 1     (1, 1, 2, 4, 10, 26, 76 ...)
 * Asal mein jodiyan banane wale brute-force backtracking se verify kiya.
 */
#include <stdio.h>
#include <assert.h>

long long f(int n) { return n <= 1 ? 1 : f(n - 1) + (n - 1) * f(n - 2); }

static int used[16];
long long brute(int n)
{
    int i = 0;
    while (i < n && used[i]) i++;
    if (i == n) return 1;
    used[i] = 1;
    long long total = brute(n);                     /* i akela rehta hai */
    for (int j = i + 1; j < n; j++)
        if (!used[j]) { used[j] = 1; total += brute(n); used[j] = 0; }   /* i, j ke saath jodi */
    used[i] = 0;
    return total;
}

int main(void)
{
    for (int n = 0; n <= 12; n++) assert(f(n) == brute(n));
    assert(f(4) == 10);
    printf("p11 OK\n");
    return 0;
}
