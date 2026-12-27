/* সমস্যা 12:
 *   for (i = 0; i < n; i++)
 *       for (j = 1; j < n; j *= 2)
 *           work();
 * ভেতরের লুপ i থেকে স্বাধীন, চলে ceil(log2 n) বার।
 * মোট = n * ceil(log2 n) -> O(n log n)
 */
#include <stdio.h>
#include <assert.h>

long long count(int n)
{
    long long c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 1; j < n; j *= 2) c++;
    return c;
}

int main(void)
{
    for (int n = 2; n <= 100000; n = n * 5 + 1) {
        int lg = 0;
        while ((1 << lg) < n) lg++;            /* ceil(log2 n) */
        assert(count(n) == (long long)n * lg);
    }
    printf("p12 OK\n");
    return 0;
}
