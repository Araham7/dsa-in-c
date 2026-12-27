/* Example 17: Advanced BIT tricks.
 *   (a) iterate over all SUBMASKS of a mask:  for (s = m; s; s = (s - 1) & m)
 *       Over all masks of n bits this visits 3^n pairs (each bit: in m and s, in m
 *       not s, not in m).
 *   (b) GRAY CODE g = i ^ (i >> 1): consecutive codes differ in exactly ONE bit
 *       (rotary encoders, Karnaugh maps, error-safe counters). Inverse by prefix XOR.
 *   (c) SUM OVER SUBSETS (SOS DP): F[mask] = sum of A[s] over all submasks s of mask,
 *       for ALL masks in O(n 2^n) instead of O(3^n):
 *          for each bit b: for each mask with bit b set: F[mask] += F[mask ^ (1<<b)]
 *   (d) lowest set bit x & -x, clear it x & (x - 1), next mask with the same popcount
 *       (Gosper's hack) - enumerate all k-subsets in order.
 * Real life: rotary encoders and ADCs use Gray code; SOS appears in "how many
 * pairs of numbers have AND = 0" style counting and in feature-flag analytics.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int main(void)
{
    long long pairs = 0;                               /* (a) */
    for (int m = 0; m < (1 << 10); m++) { pairs++; for (int s = m; s; s = (s - 1) & m) pairs++; }   /* +1 for s = 0 */
    printf("sum over masks of #submasks for n = 10: %lld (3^10 = 59049)\n", pairs);
    assert(pairs == 59049);

    for (unsigned i = 0; i < 1024; i++) {              /* (b) */
        unsigned g = i ^ (i >> 1), gn = (i + 1) ^ ((i + 1) >> 1);
        if (i < 1023) assert(__builtin_popcount(g ^ gn) == 1);   /* one bit changes */
        unsigned back = 0;
        for (unsigned x = g; x; x >>= 1) back ^= x;     /* inverse Gray: prefix XOR of shifts */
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

    int k = 3, count = 0;                              /* (d) Gosper: all 3-subsets of 8 bits */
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
