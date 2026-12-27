/* Problem 31: Binary counter amortised analysis.
 * increment(): flip trailing 1s to 0, then the next 0 to 1.
 * One increment can flip up to log n bits (e.g. 0111 -> 1000),
 * but over n increments the total flips < 2n -> O(1) amortised.
 *   bit 0 flips every time (n), bit 1 every 2nd time (n/2), bit 2 every 4th (n/4)...
 *   total = n + n/2 + n/4 + ... < 2n
 */
#include <stdio.h>
#include <assert.h>

#define BITS 32
static int bits[BITS];
static long long flips;
static int max_single;

void increment(void)
{
    int this_op = 0, i = 0;
    while (i < BITS && bits[i] == 1) {   /* trailing ones -> zero */
        bits[i++] = 0;
        flips++; this_op++;
    }
    if (i < BITS) { bits[i] = 1; flips++; this_op++; }
    if (this_op > max_single) max_single = this_op;
}

int main(void)
{
    long long n = 1 << 20;
    for (long long k = 0; k < n; k++) increment();
    printf("n=%lld increments: total flips=%lld (%.3f per op), worst single op=%d flips\n",
           n, flips, (double)flips / n, max_single);
    assert(flips < 2 * n);
    assert(max_single == 21);            /* 0111..1 (20 ones) -> 1000..0 */
    printf("p31 OK\n");
    return 0;
}
