/* Problem 21: Compute (a * b) mod m when m is close to 10^18.
 *   a * b can be ~10^36, far beyond 64 bits.
 *   (a) Binary multiplication ("Russian peasant"): like fast power but with
 *       addition - double a, add when the bit of b is 1. O(log b), never overflows
 *       because every value stays < m < 2^62... (we use the safe addmod)
 *   (b) __int128 (gcc extension): 128-bit multiply directly.
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

uint64_t addmod(uint64_t a, uint64_t b, uint64_t m)    /* a, b < m */
{
    return (a >= m - b) ? a - (m - b) : a + b;           /* avoids a + b overflow */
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
