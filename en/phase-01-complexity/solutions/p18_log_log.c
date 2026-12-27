/* Problem 18:
 *   for (i = 2; i < n; i = i * i) work();
 * i = 2, 4, 16, 256, 65536, 2^32 ...  i.e. i = 2^(2^k)
 * Stops when 2^(2^k) >= n  ->  2^k >= log2 n  ->  k >= log2(log2 n)
 *   -> O(log log n). Even for n = 2^64 that's only 6 iterations.
 */
#include <stdio.h>
#include <assert.h>

int count(unsigned long long n)
{
    int c = 0;
    for (unsigned long long i = 2; i < n; i = i * i) {
        c++;
        if (i >= (1ULL << 32)) break;          /* next square would overflow 64 bits */
    }
    return c;
}

int main(void)
{
    assert(count(3) == 1);                     /* i=2 */
    assert(count(5) == 2);                     /* i=2,4 */
    assert(count(17) == 3);                    /* i=2,4,16 */
    assert(count(65536) == 4);                 /* i=2,4,16,256 */
    assert(count(65537) == 5);                 /* ... ,65536 */
    assert(count(1ULL << 63) == 6);            /* ... ,2^32 */
    printf("p18 OK\n");
    return 0;
}
