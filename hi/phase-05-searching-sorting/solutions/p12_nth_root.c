/* प्रश्न 12: पूर्णांक n-वाँ मूल: सबसे बड़ा r जिसमें r^k <= x (x 10^18 तक)।
 *             साथ ही बताएँ कि x पूर्ण k-वीं घात है या नहीं।
 * [0, x] में r पर binary search; r^k ध्यान से निकालें, जैसे ही
 * गुणनफल x से बड़ा हो रुक जाएँ (ताकि कभी overflow न हो)।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

/* 1 लौटाता है अगर r^k <= x (बिना overflow निकाला) */
static int pow_leq(unsigned long long r, int k, unsigned long long x)
{
    unsigned long long p = 1;
    for (int i = 0; i < k; i++) {
        if (r != 0 && p > x / r) return 0;        /* p * r x से ज़्यादा होगा */
        p *= r;
    }
    return p <= x;
}

unsigned long long kth_root(unsigned long long x, int k)
{
    unsigned long long lo = 0, hi = x < 2 ? x : (x < 2000000000ULL ? x : 2000000000ULL);
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo + 1) / 2;   /* ऊपर की ओर गोल: नीचे lo = mid */
        if (pow_leq(mid, k, x)) lo = mid; else hi = mid - 1;
    }
    return lo;
}

int main(void)
{
    assert(kth_root(27, 3) == 3 && kth_root(26, 3) == 2 && kth_root(1000000000000000000ULL, 2) == 1000000000ULL);
    assert(kth_root(1ULL << 60, 3) == 1ULL << 20 && kth_root(1, 5) == 1 && kth_root(0, 2) == 0);
    for (unsigned long long x = 0; x < 200000; x += 7)
        for (int k = 2; k <= 5; k++) {
            unsigned long long r = kth_root(x, k);
            assert(pow_leq(r, k, x) && !pow_leq(r + 1, k, x));
        }
    printf("cube root of 10^18 = %llu\np12 OK\n", kth_root(1000000000000000000ULL, 3));
    return 0;
}
