/* Problem 21: Jab m 10^18 ke paas ho to (a * b) mod m nikaalo.
 *   a * b ~10^36 tak ho sakta hai, 64 bits se bahut aage.
 *   (a) Binary multiplication ("Russian peasant"): fast power jaisa par
 *       jod ke saath - a ko double karo, b ka bit 1 ho to jodo. O(log b), kabhi overflow nahi
 *       kyunki har value < m < 2^62 rehti hai... (hum safe addmod use karte hain)
 *   (b) __int128 (gcc extension): seedha 128-bit guna.
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

uint64_t addmod(uint64_t a, uint64_t b, uint64_t m)    /* a, b < m */
{
    return (a >= m - b) ? a - (m - b) : a + b;           /* a + b overflow se bachata hai */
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
