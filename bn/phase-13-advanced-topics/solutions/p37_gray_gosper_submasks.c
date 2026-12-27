/* সমস্যা 37: তিনটি চিরাচরিত bit enumeration।
 *   (a) GRAY CODE: g(i) = i ^ (i >> 1)। পরপর code ঠিক একটি bit-এ আলাদা
 *       (rotary encoder, Karnaugh map)। Inverse: bit-এর prefix XOR।
 *   (b) GOSPER'S HACK: k set bit-এর mask থেকে k set bit-এর পরের বড়
 *       mask:  c = x & -x;  r = x + c;  next = (((r ^ x) >> 2) / c) | r
 *       -> k আকারের সব C(n, k)-টি subset ঊর্ধ্বক্রমে গণনা করে।
 *   (c) SUBMASKS: for (s = m; s; s = (s - 1) & m) m-এর প্রতিটি non-empty submask ঘোরে;
 *       n bit-এর সব m-এ মোট 3^n ধাপ (প্রতিটি bit: m-এ নেই / m-এ আছে কিন্তু
 *       s-এ নেই / দুটোতেই)।
 * প্রতিটি দাবি যাচাই করা হয়।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

unsigned gray(unsigned i) { return i ^ (i >> 1); }
unsigned gray_inv(unsigned g) { unsigned i = 0; for (; g; g >>= 1) i ^= g; return i; }
unsigned gosper(unsigned x) { unsigned c = x & -x, r = x + c; return (((r ^ x) >> 2) / c) | r; }

int main(void)
{
    static char seen[1 << 16];
    for (int n = 1; n <= 16; n++) {
        memset(seen, 0, (size_t)1 << n);
        for (unsigned i = 0; i < (1u << n); i++) {
            unsigned g = gray(i);
            assert(g < (1u << n) && !seen[g] && gray_inv(g) == i);
            seen[g] = 1;
            unsigned nx = gray((i + 1) & ((1u << n) - 1));      /* wrap around-ও: cyclic */
            assert(__builtin_popcount(g ^ nx) == 1 || n == 1);
        }
    }
    for (int n = 1; n <= 16; n++) for (int k = 1; k <= n; k++) {
        long long cnt = 0, binom = 1;
        for (int i = 0; i < k; i++) binom = binom * (n - i) / (i + 1);
        unsigned prev = 0;
        for (unsigned x = (1u << k) - 1; x < (1u << n); x = gosper(x)) {
            assert(__builtin_popcount(x) == k && (cnt == 0 || x > prev));
            prev = x; cnt++;
        }
        long long brute = 0;
        for (unsigned x = 0; x < (1u << n); x++) brute += __builtin_popcount(x) == k;
        assert(cnt == binom && cnt == brute);
    }
    for (int n = 0; n <= 14; n++) {
        long long steps = 0, p3 = 1;
        for (int i = 0; i < n; i++) p3 *= 3;
        for (unsigned m = 0; m < (1u << n); m++) {
            long long c = 1;                           /* ফাঁকা submask */
            for (unsigned s = m; s; s = (s - 1) & m) { assert((s & m) == s); c++; }
            assert(c == 1LL << __builtin_popcount(m));
            steps += c;
        }
        assert(steps == p3);
    }
    printf("p37 OK\n");
    return 0;
}
