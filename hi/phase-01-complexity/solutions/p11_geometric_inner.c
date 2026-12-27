/* प्रश्न 11 (पुराना जाल):
 *   for (i = n; i > 0; i /= 2)
 *       for (j = 0; j < i; j++)
 *           work();
 * बाहर log n बार चलता है, पर अंदर i बार चलता है और i आधा होता है:
 *   n + n/2 + n/4 + ... + 1 < 2n   ->   O(n),  O(n log n) नहीं।
 */
#include <stdio.h>
#include <assert.h>

long long count(long long n)
{
    long long c = 0;
    for (long long i = n; i > 0; i /= 2)
        for (long long j = 0; j < i; j++) c++;
    return c;
}

int main(void)
{
    for (long long n = 1; n <= 10000000; n = n * 3 + 1) {
        long long c = count(n);
        assert(c >= n && c < 2 * n);          /* n और 2n के बीच -> Theta(n) */
    }
    printf("n=1000000 -> %lld iterations (< 2n)\np11 OK\n", count(1000000));
    return 0;
}
