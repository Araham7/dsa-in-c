/* Problem 31: Binary counter ka amortised analysis.
 * increment(): peeche ke 1s ko 0 karo, phir agle 0 ko 1.
 * Ek increment log n bits tak palat sakta hai (jaise 0111 -> 1000),
 * par n increments par kul flips < 2n -> O(1) amortised.
 *   bit 0 har baar palat-ta hai (n), bit 1 har doosri baar (n/2), bit 2 har chauthi (n/4)...
 *   kul = n + n/2 + n/4 + ... < 2n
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
    while (i < BITS && bits[i] == 1) {   /* peeche ke ones -> zero */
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
