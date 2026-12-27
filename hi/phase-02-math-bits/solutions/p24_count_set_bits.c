/* प्रश्न 24: 32-bit unsigned संख्या के 1-बिट तीन तरीकों से गिनें।
 *   सीधा (सभी 32 बिट जाँचें), Kernighan (x &= x-1), 256 प्रविष्टियों की lookup तालिका
 *   (हर बाइट एक तालिका lookup से गिनें: कुल 4 lookup)।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int pc_naive(uint32_t x) { int c = 0; for (int i = 0; i < 32; i++) c += (x >> i) & 1; return c; }
int pc_kern(uint32_t x)  { int c = 0; while (x) { x &= x - 1; c++; } return c; }

static uint8_t table[256];
void build_table(void) { for (int i = 1; i < 256; i++) table[i] = table[i >> 1] + (i & 1); }
int pc_table(uint32_t x)
{
    return table[x & 0xFF] + table[(x >> 8) & 0xFF] + table[(x >> 16) & 0xFF] + table[x >> 24];
}

int main(void)
{
    build_table();
    uint32_t x = 2463534242u;
    for (int i = 0; i < 200000; i++) {
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;              /* xorshift यादृच्छिक संख्याएँ */
        int a = pc_naive(x);
        assert(a == pc_kern(x) && a == pc_table(x) && a == __builtin_popcount(x));
    }
    assert(pc_kern(0) == 0 && pc_kern(0xFFFFFFFFu) == 32 && pc_kern(11) == 3);
    printf("p24 OK\n");
    return 0;
}
