/* प्रश्न 31: बाइनरी काउंटर का amortised विश्लेषण।
 * increment(): पीछे के 1 को 0 करें, फिर अगले 0 को 1।
 * एक वृद्धि log n बिट तक पलट सकती है (जैसे 0111 -> 1000),
 * पर n वृद्धियों पर कुल पलटाव < 2n -> O(1) amortised।
 *   बिट 0 हर बार पलटता है (n), बिट 1 हर दूसरी बार (n/2), बिट 2 हर चौथी (n/4)...
 *   कुल = n + n/2 + n/4 + ... < 2n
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
    while (i < BITS && bits[i] == 1) {   /* पीछे के 1 -> शून्य */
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
    assert(max_single == 21);            /* 0111..1 (20 एक) -> 1000..0 */
    printf("p31 OK\n");
    return 0;
}
