/* সমস্যা 30: 32-bit unsigned পূর্ণসংখ্যার বিট উল্টাও।
 *   00000010100101000001111010011100 -> 00111001011110000010100101000000
 * (a) লুপ: ফলকে বাঁয়ে শিফট করো, x-এর সবচেয়ে নিচের বিট যোগ করো, x-কে ডানে শিফট করো। O(32)
 * (b) ভাগ করে জয়: অর্ধেক অদলবদল, তারপর চতুর্থাংশ, ... মাস্কের 5 ধাপ।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

uint32_t rev_loop(uint32_t x)
{
    uint32_t r = 0;
    for (int i = 0; i < 32; i++) {
        r = (r << 1) | (x & 1);
        x >>= 1;
    }
    return r;
}

uint32_t rev_masks(uint32_t x)
{
    x = (x >> 16) | (x << 16);                                   /* 16-bit অর্ধেক অদলবদল */
    x = ((x & 0xFF00FF00u) >> 8) | ((x & 0x00FF00FFu) << 8);     /* বাইট অদলবদল         */
    x = ((x & 0xF0F0F0F0u) >> 4) | ((x & 0x0F0F0F0Fu) << 4);     /* nibble অদলবদল       */
    x = ((x & 0xCCCCCCCCu) >> 2) | ((x & 0x33333333u) << 2);     /* জোড়া অদলবদল         */
    x = ((x & 0xAAAAAAAAu) >> 1) | ((x & 0x55555555u) << 1);     /* একক বিট অদলবদল   */
    return x;
}

int main(void)
{
    assert(rev_loop(43261596u) == 964176192u);
    assert(rev_loop(1u) == 0x80000000u);
    uint32_t x = 88172645u;
    for (int i = 0; i < 100000; i++) {
        x = x * 1664525u + 1013904223u;
        assert(rev_loop(x) == rev_masks(x));
        assert(rev_loop(rev_loop(x)) == x);
    }
    printf("p30 OK\n");
    return 0;
}
