/* সমস্যা 31: বাইনারি কাউন্টারের amortised বিশ্লেষণ।
 * increment(): পেছনের 1-গুলো 0 করো, তারপর পরের 0-কে 1।
 * একটি বৃদ্ধি log n বিট পর্যন্ত উল্টাতে পারে (যেমন 0111 -> 1000),
 * কিন্তু n বৃদ্ধিতে মোট উল্টানো < 2n -> O(1) amortised।
 *   বিট 0 প্রতিবার উল্টায় (n), বিট 1 প্রতি দ্বিতীয়বার (n/2), বিট 2 প্রতি চতুর্থবার (n/4)...
 *   মোট = n + n/2 + n/4 + ... < 2n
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
    while (i < BITS && bits[i] == 1) {   /* পেছনের 1 -> শূন্য */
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
    assert(max_single == 21);            /* 0111..1 (20টি এক) -> 1000..0 */
    printf("p31 OK\n");
    return 0;
}
