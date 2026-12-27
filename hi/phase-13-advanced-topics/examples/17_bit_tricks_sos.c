/* उदाहरण 17: Advanced BIT tricks।
 *   (a) एक mask के सभी SUBMASKS पर iterate:  for (s = m; s; s = (s - 1) & m)
 *       n bits के सभी masks पर यह 3^n जोड़ियाँ visit करता है (हर bit: m और s में, m में
 *       s में नहीं, m में नहीं)।
 *   (b) GRAY CODE g = i ^ (i >> 1): लगातार codes ठीक एक bit में अलग होते हैं
 *       (rotary encoders, Karnaugh maps, error-safe counters)। Inverse prefix XOR से।
 *   (c) SUM OVER SUBSETS (SOS DP): F[mask] = mask के सभी submasks s पर A[s] का sum,
 *       सभी masks के लिए O(3^n) की जगह O(n 2^n) में:
 *          हर bit b के लिए: bit b set वाले हर mask के लिए: F[mask] += F[mask ^ (1<<b)]
 *   (d) सबसे नीचा set bit x & -x, उसे clear x & (x - 1), समान popcount वाला अगला mask
 *       (Gosper's hack) - क्रम में सभी k-subsets enumerate करें।
 * असल ज़िंदगी: rotary encoders और ADCs Gray code इस्तेमाल करते हैं; SOS "कितनी
 * संख्या जोड़ियों का AND = 0 है" जैसी गिनती और feature-flag analytics में आता है।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int main(void)
{
    long long pairs = 0;                               /* (a) */
    for (int m = 0; m < (1 << 10); m++) { pairs++; for (int s = m; s; s = (s - 1) & m) pairs++; }   /* s = 0 के लिए +1 */
    printf("sum over masks of #submasks for n = 10: %lld (3^10 = 59049)\n", pairs);
    assert(pairs == 59049);

    for (unsigned i = 0; i < 1024; i++) {              /* (b) */
        unsigned g = i ^ (i >> 1), gn = (i + 1) ^ ((i + 1) >> 1);
        if (i < 1023) assert(__builtin_popcount(g ^ gn) == 1);   /* एक बिट बदलता है */
        unsigned back = 0;
        for (unsigned x = g; x; x >>= 1) back ^= x;     /* inverse Gray: shifts का prefix XOR */
        assert(back == i);
    }

    int n = 12;                                        /* (c) */
    static long long A[1 << 12], F[1 << 12];
    for (int m = 0; m < (1 << n); m++) A[m] = F[m] = rnd(0, 100);
    for (int b = 0; b < n; b++) for (int m = 0; m < (1 << n); m++) if (m >> b & 1) F[m] += F[m ^ (1 << b)];
    for (int it = 0; it < 300; it++) {
        int m = rnd(0, (1 << n) - 1);
        long long s = 0;
        for (int sub = m; ; sub = (sub - 1) & m) { s += A[sub]; if (!sub) break; }
        assert(F[m] == s);
    }

    int k = 3, count = 0;                              /* (d) Gosper: 8 bits के सभी 3-subsets */
    for (unsigned x = (1u << k) - 1; x < (1u << 8); ) {
        assert(__builtin_popcount(x) == k);
        count++;
        unsigned c = x & -x, r = x + c;
        x = (((r ^ x) >> 2) / c) | r;
    }
    assert(count == 56);                               /* C(8, 3) */
    printf("Gray code, SOS DP and Gosper's hack OK\n");
    return 0;
}
