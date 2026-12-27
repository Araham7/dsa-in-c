/* उदाहरण 10: SUBSET SUM और PARTITION।
 *   क्या ठीक sum T वाला subset है?   (knapsack जहाँ value = weight, उत्तर हाँ/नहीं)
 *   can[s] = can[s] OR can[s - x]     हर x के लिए, s नीचे की ओर
 * दो बराबर-sum आधों में PARTITION = T = total / 2 के साथ subset sum।
 * BITSET TRICK: can[] को एक बड़े integer के bits की तरह रखें; x जोड़ना है
 *   bits |= bits << x       - हर machine operation में 64 sums (C में तेज़!)
 * साथ ही: सबसे क़रीबी संभव split (|sumA - sumB| minimise करें)।
 * असल ज़िंदगी: restaurant bill ठीक-ठीक बाँटना; दो machines पर load balance करना।
 * Subsets पर brute force से जाँचा गया।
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

/* bitset संस्करण: words[k] bit j <=> sum 64k + j पहुँचने लायक */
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
