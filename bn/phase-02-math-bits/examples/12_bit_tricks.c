/*
 * 12_bit_tricks.c
 * ---------------
 * বিষয় : সবচেয়ে কাজের বিট কৌশল।
 *
 *   x & (x - 1)   -> x যার সবচেয়ে নিচের সেট বিট সরানো        1011000 -> 1010000
 *   x & -x        -> শুধু সবচেয়ে নিচের সেট বিট                1011000 -> 0001000
 *   x দুইয়ের ঘাত  <=>  x > 0 && (x & (x - 1)) == 0
 *
 * x & (x-1) কেন কাজ করে:  x     = ...1 0 0 0
 *                       x - 1 = ...0 1 1 1   (ধার নিচের 1 আর তার নিচের 0-গুলো উল্টে দেয়)
 *                       AND   = ...0 0 0 0
 *
 * সেট বিট গোনা ("popcount"):
 *   সব বিটে সাধারণ লুপ                 O(বিটের সংখ্যা)
 *   Kernighan: x &= x - 1 বারবার       O(সেট বিটের সংখ্যা)
 *   __builtin_popcount(x)              বেশিরভাগ মেশিনে একটি CPU নির্দেশ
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
    while (x) { x &= x - 1; c++; }       /* প্রতি ধাপে একটি সেট বিট সরে */
    return c;
}

int is_power_of_two(uint32_t x) { return x != 0 && (x & (x - 1)) == 0; }

/* 4-এর ঘাত: এমন দুইয়ের ঘাত যার একমাত্র বিট জোড় অবস্থানে */
int is_power_of_four(uint32_t x) { return is_power_of_two(x) && (x & 0x55555555u); }

int main(void)
{
    uint32_t x = 88;                     /* 101 1000 */
    printf("x = 88, x & (x-1) = %u, x & -x = %u\n", x & (x - 1), x & (~x + 1));
    /* unsigned মানে ~x + 1 হলো -x (two's complement) */

    for (uint32_t v = 0; v <= 70; v++)
        assert(popcount_naive(v) == popcount_kernighan(v) && popcount_naive(v) == __builtin_popcount(v));
    printf("popcount(255) = %d, popcount(0xF0F0F0F0) = %d\n",
           popcount_kernighan(255), popcount_kernighan(0xF0F0F0F0u));

    printf("powers of two up to 100: ");
    for (uint32_t v = 0; v <= 100; v++) if (is_power_of_two(v)) printf("%u ", v);
    printf("\npowers of four up to 300: ");
    for (uint32_t v = 0; v <= 300; v++) if (is_power_of_four(v)) printf("%u ", v);
    printf("\n");

    /* gcc builtins (দ্রুত, তবে popcount বাদে x == 0-এ অসংজ্ঞায়িত) */
    uint32_t y = 40;                     /* 101000 */
    printf("40: trailing zeros = %d, leading zeros (32-bit) = %d, index of highest bit = %d\n",
           __builtin_ctz(y), __builtin_clz(y), 31 - __builtin_clz(y));

    /* n-এর সমান বা বড় পরের দুইয়ের ঘাত */
    uint32_t n = 37, p = 1;
    while (p < n) p <<= 1;
    printf("smallest power of two >= 37 is %u\n", p);

    /* বিট 5 (মান 32) উল্টে অক্ষরের কেস বদলাও */
    printf("'a' ^ 32 = '%c', 'Q' ^ 32 = '%c'\n", 'a' ^ 32, 'Q' ^ 32);
    return 0;
}
