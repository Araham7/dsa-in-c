/* प्रश्न 36: हर पास-पास के बिटों की जोड़ी स्वैप करें (bit 0 <-> bit 1, bit 2 <-> bit 3 ...)।
 *   23 = 0001 0111  ->  0010 1011 = 43
 *   सम बिट मास्क 0x55555555 (0101...), विषम बिट मास्क 0xAAAAAAAA (1010...)
 *   result = ((x & 0xAAAAAAAA) >> 1) | ((x & 0x55555555) << 1)
 * साथ ही: दो बिट स्थान i, j सिर्फ़ तब स्वैप करें जब वे अलग हों।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

uint32_t swap_pairs(uint32_t x) { return ((x & 0xAAAAAAAAu) >> 1) | ((x & 0x55555555u) << 1); }

uint32_t swap_bits(uint32_t x, int i, int j)
{
    if (((x >> i) & 1) != ((x >> j) & 1))
        x ^= (1u << i) | (1u << j);              /* दोनों पलटना = उन्हें स्वैप करना */
    return x;
}

int main(void)
{
    assert(swap_pairs(23) == 43);
    assert(swap_pairs(2) == 1);
    assert(swap_pairs(swap_pairs(0xDEADBEEFu)) == 0xDEADBEEFu);
    assert(swap_bits(0x1, 0, 4) == 0x10);
    assert(swap_bits(0x11, 0, 4) == 0x11);
    printf("p36 OK\n");
    return 0;
}
