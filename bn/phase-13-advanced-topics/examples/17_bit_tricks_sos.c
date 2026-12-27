/* উদাহরণ 17: Advanced BIT কৌশল।
 *   (a) একটি mask-এর সব SUBMASK-এ iterate:  for (s = m; s; s = (s - 1) & m)
 *       n bit-এর সব mask-এ এটি 3^n জোড়া ঘোরে (প্রতিটি bit: m আর s-এ, m-এ
 *       s-এ নয়, m-এ নয়)।
 *   (b) GRAY CODE g = i ^ (i >> 1): পরপর code ঠিক একটি bit-এ আলাদা
 *       (rotary encoder, Karnaugh map, error-safe counter)। Inverse prefix XOR দিয়ে।
 *   (c) SUM OVER SUBSETS (SOS DP): F[mask] = mask-এর সব submask s-এর ওপর A[s]-এর যোগফল,
 *       সব mask-এর জন্য O(3^n)-এর বদলে O(n 2^n)-এ:
 *          প্রতিটি bit b-এর জন্য: bit b set এমন প্রতিটি mask-এ: F[mask] += F[mask ^ (1<<b)]
 *   (d) সর্বনিম্ন set bit x & -x, clear x & (x - 1), একই popcount-এর পরের mask
 *       (Gosper's hack) - ক্রমে সব k-subset গণনা করো।
 * বাস্তব জীবন: rotary encoder আর ADC Gray code ব্যবহার করে; SOS "কতগুলো
 * সংখ্যাজোড়ার AND = 0" ধরনের গণনা আর feature-flag analytics-এ আসে।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int main(void)
{
    long long pairs = 0;                               /* (a) */
    for (int m = 0; m < (1 << 10); m++) { pairs++; for (int s = m; s; s = (s - 1) & m) pairs++; }   /* s = 0-এর জন্য +1 */
    printf("sum over masks of #submasks for n = 10: %lld (3^10 = 59049)\n", pairs);
    assert(pairs == 59049);

    for (unsigned i = 0; i < 1024; i++) {              /* (b) */
        unsigned g = i ^ (i >> 1), gn = (i + 1) ^ ((i + 1) >> 1);
        if (i < 1023) assert(__builtin_popcount(g ^ gn) == 1);   /* একটি বিট বদলায় */
        unsigned back = 0;
        for (unsigned x = g; x; x >>= 1) back ^= x;     /* inverse Gray: shift-এর prefix XOR */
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

    int k = 3, count = 0;                              /* (d) Gosper: 8 bit-এর সব 3-subset */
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
