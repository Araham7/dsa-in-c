/*
 * 12_bit_tricks.c
 * ---------------
 * Topic : The most useful bit tricks.
 *
 *   x & (x - 1)   -> x with its LOWEST set bit removed      1011000 -> 1010000
 *   x & -x        -> ONLY the lowest set bit                1011000 -> 0001000
 *   x is a power of two  <=>  x > 0 && (x & (x - 1)) == 0
 *
 * Why x & (x-1) works:  x     = ...1 0 0 0
 *                       x - 1 = ...0 1 1 1   (borrow flips the lowest 1 and the 0s below it)
 *                       AND   = ...0 0 0 0
 *
 * Counting set bits ("popcount"):
 *   naive loop over all bits         O(number of bits)
 *   Kernighan: repeat x &= x - 1     O(number of SET bits)
 *   __builtin_popcount(x)            one CPU instruction on most machines
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int popcount_naive(uint32_t x)
{
    int c = 0;
    while (x) { c += x & 1; x >>= 1; }
    return c;
}

int popcount_kernighan(uint32_t x)
{
    int c = 0;
    while (x) { x &= x - 1; c++; }       /* each step removes one set bit */
    return c;
}

int is_power_of_two(uint32_t x) { return x != 0 && (x & (x - 1)) == 0; }

/* power of 4: a power of two whose single bit is at an EVEN position */
int is_power_of_four(uint32_t x) { return is_power_of_two(x) && (x & 0x55555555u); }

int main(void)
{
    uint32_t x = 88;                     /* 101 1000 */
    printf("x = 88, x & (x-1) = %u, x & -x = %u\n", x & (x - 1), x & (~x + 1));
    /* ~x + 1 is -x for unsigned values (two's complement) */

    for (uint32_t v = 0; v <= 70; v++)
        assert(popcount_naive(v) == popcount_kernighan(v) && popcount_naive(v) == __builtin_popcount(v));
    printf("popcount(255) = %d, popcount(0xF0F0F0F0) = %d\n",
           popcount_kernighan(255), popcount_kernighan(0xF0F0F0F0u));

    printf("powers of two up to 100: ");
    for (uint32_t v = 0; v <= 100; v++) if (is_power_of_two(v)) printf("%u ", v);
    printf("\npowers of four up to 300: ");
    for (uint32_t v = 0; v <= 300; v++) if (is_power_of_four(v)) printf("%u ", v);
    printf("\n");

    /* gcc builtins (fast, but undefined for x == 0 except popcount) */
    uint32_t y = 40;                     /* 101000 */
    printf("40: trailing zeros = %d, leading zeros (32-bit) = %d, index of highest bit = %d\n",
           __builtin_ctz(y), __builtin_clz(y), 31 - __builtin_clz(y));

    /* next power of two >= n */
    uint32_t n = 37, p = 1;
    while (p < n) p <<= 1;
    printf("smallest power of two >= 37 is %u\n", p);

    /* Change case of a letter by toggling bit 5 (value 32) */
    printf("'a' ^ 32 = '%c', 'Q' ^ 32 = '%c'\n", 'a' ^ 32, 'Q' ^ 32);
    return 0;
}
