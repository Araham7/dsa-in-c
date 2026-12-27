/*
 * 12_bit_tricks.c
 * ---------------
 * Topic : Sabse kaam ki bit tricks.
 *
 *   x & (x - 1)   -> x jiska SABSE NEECHE ka set bit hata diya    1011000 -> 1010000
 *   x & -x        -> SIRF sabse neeche ka set bit                1011000 -> 0001000
 *   x do ki power hai  <=>  x > 0 && (x & (x - 1)) == 0
 *
 * x & (x-1) kyun kaam karta hai:  x     = ...1 0 0 0
 *                       x - 1 = ...0 1 1 1   (udhaar sabse neeche ka 1 aur uske neeche ke 0 palat deta hai)
 *                       AND   = ...0 0 0 0
 *
 * Set bits ginna ("popcount"):
 *   saare bits par naive loop          O(bits ki sankhya)
 *   Kernighan: x &= x - 1 dohrao       O(SET bits ki sankhya)
 *   __builtin_popcount(x)              zyadatar machines par ek CPU instruction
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
    while (x) { x &= x - 1; c++; }       /* har step ek set bit hatata hai */
    return c;
}

int is_power_of_two(uint32_t x) { return x != 0 && (x & (x - 1)) == 0; }

/* 4 ki power: do ki power jiska akela bit EVEN position par ho */
int is_power_of_four(uint32_t x) { return is_power_of_two(x) && (x & 0x55555555u); }

int main(void)
{
    uint32_t x = 88;                     /* 101 1000 */
    printf("x = 88, x & (x-1) = %u, x & -x = %u\n", x & (x - 1), x & (~x + 1));
    /* unsigned values ke liye ~x + 1 -x hai (two's complement) */

    for (uint32_t v = 0; v <= 70; v++)
        assert(popcount_naive(v) == popcount_kernighan(v) && popcount_naive(v) == __builtin_popcount(v));
    printf("popcount(255) = %d, popcount(0xF0F0F0F0) = %d\n",
           popcount_kernighan(255), popcount_kernighan(0xF0F0F0F0u));

    printf("powers of two up to 100: ");
    for (uint32_t v = 0; v <= 100; v++) if (is_power_of_two(v)) printf("%u ", v);
    printf("\npowers of four up to 300: ");
    for (uint32_t v = 0; v <= 300; v++) if (is_power_of_four(v)) printf("%u ", v);
    printf("\n");

    /* gcc builtins (tez, par popcount ke alawa x == 0 ke liye undefined) */
    uint32_t y = 40;                     /* 101000 */
    printf("40: trailing zeros = %d, leading zeros (32-bit) = %d, index of highest bit = %d\n",
           __builtin_ctz(y), __builtin_clz(y), 31 - __builtin_clz(y));

    /* n se badi ya barabar agli do ki power */
    uint32_t n = 37, p = 1;
    while (p < n) p <<= 1;
    printf("smallest power of two >= 37 is %u\n", p);

    /* Bit 5 (value 32) palat kar letter ka case badlo */
    printf("'a' ^ 32 = '%c', 'Q' ^ 32 = '%c'\n", 'a' ^ 32, 'Q' ^ 32);
    return 0;
}
