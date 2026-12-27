/* प्रश्न 30: एक डायनेमिक ऐरे भर जाने पर +k (k स्थिरांक) से बढ़ता है।
 *   सिद्ध करें कि n push Theta(n^2/k) कॉपी लेते हैं, यानी हर push O(n)।
 *   x2 वृद्धि के साथ कुल कॉपी < 2n हैं, यानी O(1) amortised।
 *
 * +k: कॉपी आकार k, 2k, 3k, ..., (n/k)k पर होती हैं:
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
