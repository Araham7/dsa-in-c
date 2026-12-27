/* प्रश्न 21: जब m 10^18 के पास हो तो (a * b) mod m निकालें।
 *   a * b ~10^36 तक हो सकता है, 64 बिट से बहुत आगे।
 *   (a) बाइनरी गुणा ("Russian peasant"): fast power जैसा पर
 *       जोड़ के साथ - a को दोगुना करें, b का बिट 1 हो तो जोड़ें। O(log b), कभी ओवरफ़्लो नहीं
 *       क्योंकि हर मान < m < 2^62 रहता है... (हम सुरक्षित addmod इस्तेमाल करते हैं)
 *   (b) __int128 (gcc extension): सीधा 128-bit गुणा।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

uint64_t addmod(uint64_t a, uint64_t b, uint64_t m)    /* a, b < m */
{
    return (a >= m - b) ? a - (m - b) : a + b;           /* a + b ओवरफ़्लो से बचाता है */
}

uint64_t mulmod_binary(uint64_t a, uint64_t b, uint64_t m)
{
    uint64_t r = 0;
    a %= m;
    while (b > 0) {
        if (b & 1) r = addmod(r, a, m);
        a = addmod(a, a, m);                             /* a * 2 mod m */
        b >>= 1;
    }
    return r;
}

uint64_t mulmod_int128(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

int main(void)
{
    uint64_t m = 1000000000000000003ULL;                 /* ~10^18 */
    uint64_t a = 999999999999999999ULL, b = 888888888888888888ULL;
    uint64_t x = mulmod_binary(a, b, m), y = mulmod_int128(a, b, m);
    printf("a*b mod m = %llu\n", (unsigned long long)x);
    assert(x == y);
    for (uint64_t i = 1; i < 3000; i++) {
        uint64_t p = i * 0x9E3779B97F4A7C15ULL, q = i * 0xBF58476D1CE4E5B9ULL;
        assert(mulmod_binary(p, q, m) == mulmod_int128(p, q, m));
    }
    assert(mulmod_binary(UINT64_MAX, UINT64_MAX, UINT64_MAX - 58) == mulmod_int128(UINT64_MAX, UINT64_MAX, UINT64_MAX - 58));
    printf("p21 OK\n");
    return 0;
}
