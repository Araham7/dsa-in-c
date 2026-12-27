/* Example 17: Advanced BIT tricks.
 *   (a) ek mask ke saare SUBMASKS par iterate:  for (s = m; s; s = (s - 1) & m)
 *       n bits ke saare masks par yeh 3^n jodiyan visit karta hai (har bit: m aur s mein, m mein
 *       s mein nahi, m mein nahi).
 *   (b) GRAY CODE g = i ^ (i >> 1): lagaatar codes exact EK bit mein alag hote hain
 *       (rotary encoders, Karnaugh maps, error-safe counters). Inverse prefix XOR se.
 *   (c) SUM OVER SUBSETS (SOS DP): F[mask] = mask ke saare submasks s par A[s] ka sum,
 *       SAARE masks ke liye O(3^n) ki jagah O(n 2^n) mein:
 *          har bit b ke liye: bit b set wale har mask ke liye: F[mask] += F[mask ^ (1<<b)]
 *   (d) sabse neecha set bit x & -x, use clear x & (x - 1), same popcount wala agla mask
 *       (Gosper's hack) - kram mein saare k-subsets enumerate karo.
 * Asli zindagi: rotary encoders aur ADCs Gray code use karte hain; SOS "kitni
 * number jodiyon ka AND = 0 hai" jaisi ginti aur feature-flag analytics mein aata hai.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int main(void)
{
    long long pairs = 0;                               /* (a) */
    for (int m = 0; m < (1 << 10); m++) { pairs++; for (int s = m; s; s = (s - 1) & m) pairs++; }   /* s = 0 ke liye +1 */
    printf("sum over masks of #submasks for n = 10: %lld (3^10 = 59049)\n", pairs);
    assert(pairs == 59049);

    for (unsigned i = 0; i < 1024; i++) {              /* (b) */
        unsigned g = i ^ (i >> 1), gn = (i + 1) ^ ((i + 1) >> 1);
        if (i < 1023) assert(__builtin_popcount(g ^ gn) == 1);   /* ek bit badalta hai */
        unsigned back = 0;
        for (unsigned x = g; x; x >>= 1) back ^= x;     /* inverse Gray: shifts ka prefix XOR */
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

    int k = 3, count = 0;                              /* (d) Gosper: 8 bits ke saare 3-subsets */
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
