/* Problem 37: Teen classic bit enumerations.
 *   (a) GRAY CODE: g(i) = i ^ (i >> 1). Lagaatar codes exact EK bit mein alag hote hain
 *       (rotary encoders, Karnaugh maps). Inverse: bits ka prefix XOR.
 *   (b) GOSPER'S HACK: k set bits wale mask se, k set bits wala AGLA bada
 *       mask:  c = x & -x;  r = x + c;  next = (((r ^ x) >> 2) / c) | r
 *       -> size k ke saare C(n, k) subsets badhte kram mein enumerate karta hai.
 *   (c) SUBMASKS: for (s = m; s; s = (s - 1) & m) m ka har non-empty submask visit karta hai;
 *       n bits ke saare m par yeh kul 3^n steps hain (har bit: m mein nahi / m mein par
 *       s mein nahi / dono mein).
 * Har daava check kiya jaata hai.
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
            unsigned nx = gray((i + 1) & ((1u << n) - 1));      /* wrap around bhi: cyclic */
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
            long long c = 1;                           /* khaali submask */
            for (unsigned s = m; s; s = (s - 1) & m) { assert((s & m) == s); c++; }
            assert(c == 1LL << __builtin_popcount(m));
            steps += c;
        }
        assert(steps == p3);
    }
    printf("p37 OK\n");
    return 0;
}
