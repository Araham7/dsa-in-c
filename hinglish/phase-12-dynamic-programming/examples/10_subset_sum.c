/* Example 10: SUBSET SUM aur PARTITION.
 *   Kya exact sum T wala subset hai?   (knapsack jahan value = weight, jawab haan/nahi)
 *   can[s] = can[s] OR can[s - x]     har x ke liye, s NEECHE ki taraf
 * Do barabar-sum aadhon mein PARTITION = T = total / 2 ke saath subset sum.
 * BITSET TRICK: can[] ko ek bade integer ke bits ki tarah rakho; x jodna hai
 *   bits |= bits << x       - har machine operation mein 64 sums (C mein tez!)
 * Saath hi: sabse kareebi sambhav split (|sumA - sumB| minimise karo).
 * Asli zindagi: restaurant bill exact baantna; do machines par load balance karna.
 * Subsets par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXS 4096
int subset_sum(const int *a, int n, int T)
{
    char can[MAXS + 1] = {0};
    can[0] = 1;
    for (int i = 0; i < n; i++) for (int s = T; s >= a[i]; s--) if (can[s - a[i]]) can[s] = 1;
    return can[T];
}

/* bitset version: words[k] bit j <=> sum 64k + j pahunchne laayak */
#define WORDS (MAXS / 64 + 1)
static void shift_or(uint64_t *bits, int x)            /* bits |= bits << x */
{
    int ws = x / 64, bs = x % 64;
    for (int k = WORDS - 1; k >= ws; k--) {
        uint64_t v = bits[k - ws] << bs;
        if (bs && k - ws - 1 >= 0) v |= bits[k - ws - 1] >> (64 - bs);
        bits[k] |= v;
    }
}
int min_split_difference(const int *a, int n)
{
    uint64_t bits[WORDS] = {0};
    int total = 0;
    bits[0] = 1;
    for (int i = 0; i < n; i++) { shift_or(bits, a[i]); total += a[i]; }
    for (int s = total / 2; s >= 0; s--) if (bits[s / 64] >> (s % 64) & 1) return total - 2 * s;
    return total;
}

int main(void)
{
    int a[] = {1, 5, 11, 5};
    assert(subset_sum(a, 4, 11) && min_split_difference(a, 4) == 0);
    int x[16];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 14), T = rnd(0, 120), total = 0;
        for (int i = 0; i < n; i++) { x[i] = rnd(1, 40); total += x[i]; }
        int want = 0, bestdiff = total;
        for (int mask = 0; mask < (1 << n); mask++) {
            int s = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) s += x[i];
            if (s == T) want = 1;
            int d = total - 2 * s; if (d < 0) d = -d;
            if (d < bestdiff) bestdiff = d;
        }
        assert(subset_sum(x, n, T) == want && min_split_difference(x, n) == bestdiff);
    }
    printf("subset sum and partition OK\n");
    return 0;
}
