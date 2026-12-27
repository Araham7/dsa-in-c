/* Problem 18:
 *   for (i = 2; i < n; i = i * i) work();
 * i = 2, 4, 16, 256, 65536, 2^32 ...  yaani i = 2^(2^k)
 * Tab rukta hai jab 2^(2^k) >= n  ->  2^k >= log2 n  ->  k >= log2(log2 n)
 *   -> O(log log n). n = 2^64 ke liye bhi ye sirf 6 iterations hai.
 */
#include <stdio.h>
#include <assert.h>

int count(unsigned long long n)
{
    int c = 0;
    for (unsigned long long i = 2; i < n; i = i * i) {
        c++;
        if (i >= (1ULL << 32)) break;          /* agla square 64 bits ko overflow karega */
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
