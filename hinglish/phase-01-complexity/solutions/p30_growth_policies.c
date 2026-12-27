/* Problem 30: Ek dynamic array bhar jaane par +k (k constant) se badhta hai.
 *   Saabit karo ki n pushes Theta(n^2/k) copies lete hain, yaani har push O(n).
 *   x2 growth ke saath kul copies < 2n hain, yaani O(1) amortised.
 *
 * +k: copies size k, 2k, 3k, ..., (n/k)k par hoti hain:
 *     k(1 + 2 + ... + n/k) = k * (n/k)(n/k + 1)/2 ~ n^2 / (2k)
 */
#include <stdio.h>
#include <assert.h>

long long copies_add(long long n, long long k)
{
    long long size = 0, cap = k, c = 0;
    for (long long i = 0; i < n; i++) {
        if (size == cap) { c += size; cap += k; }
        size++;
    }
    return c;
}

long long copies_double(long long n)
{
    long long size = 0, cap = 1, c = 0;
    for (long long i = 0; i < n; i++) {
        if (size == cap) { c += size; cap *= 2; }
        size++;
    }
    return c;
}

int main(void)
{
    long long n = 1000000;
    for (long long k = 1; k <= 10000; k *= 10) {
        long long c = copies_add(n, k);
        double expected = (double)n * n / (2.0 * k);
        printf("+%-6lld copies = %14lld   n^2/(2k) = %14.0f\n", k, c, expected);
        assert(c > 0.95 * expected && c < 1.05 * expected);
    }
    long long d = copies_double(n);
    printf("x2      copies = %14lld   (< 2n = %lld)\n", d, 2 * n);
    assert(d < 2 * n);
    printf("p30 OK\n");
    return 0;
}
