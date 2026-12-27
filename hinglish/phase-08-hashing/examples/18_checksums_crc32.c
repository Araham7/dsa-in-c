/* Example 18: ERROR DETECTION ke liye hashes - checksums aur CRC-32.
 *
 * Hashing jaisa hi idea (bada data -> chhota number), alag lakshya: UART frame,
 * flash image, network packet ya ZIP file mein kharab data pakadna.
 *   - bytes ka jod (mod 256)   : badle hue bytes aur kai errors chook jaata hai
 *   - bytes ka XOR             : same bit mein koi bhi sam sankhya ke flips chook jaata hai
 *   - Fletcher-16              : position ko samajhta hai (do chalte jod)
 *   - CRC-32 (IEEE, poly 0xEDB88320 reflected): 32 bits tak ke saare burst errors pakadta hai,
 *                                Ethernet, ZIP, PNG use karte hain. Table-driven: har byte par 1 lookup.
 * Security ke liye NAHI: koi bhi CRC jaali bana sakta hai. Uske liye SHA-256 (cryptographic hash) use karo.
 *
 * Hum CRC-32("123456789") == 0xCBF43926 (standard check value) jaanchte hain aur
 * ginte hain ki har tareeka kitne random single-swap / double-flip corruptions chook jaata hai.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static uint32_t crc_table[256];
static void crc_init(void)
{
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        crc_table[i] = c;
    }
}
uint32_t crc32(const uint8_t *d, size_t n)
{
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = crc_table[(c ^ *d++) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}
uint32_t sum8(const uint8_t *d, size_t n) { uint32_t s = 0; while (n--) s = (s + *d++) & 0xFF; return s; }
uint32_t xor8(const uint8_t *d, size_t n) { uint32_t s = 0; while (n--) s ^= *d++; return s; }
uint32_t fletcher16(const uint8_t *d, size_t n)
{
    uint32_t a = 0, b = 0;
    while (n--) { a = (a + *d++) % 255; b = (b + a) % 255; }
    return (b << 8) | a;
}

int main(void)
{
    crc_init();
    assert(crc32((const uint8_t *)"123456789", 9) == 0xCBF43926u);
    printf("CRC-32(\"123456789\") = 0x%08X (standard check value)\n", crc32((const uint8_t *)"123456789", 9));

    uint32_t (*f[])(const uint8_t *, size_t) = {sum8, xor8, fletcher16, crc32};
    const char *name[] = {"sum8", "xor8", "fletcher16", "crc32"};
    printf("missed corruptions out of 10000 (64-byte frames):\n  method       swap 2 bytes   flip same bit in 2 bytes\n");
    for (int m = 0; m < 4; m++) {
        int miss_swap = 0, miss_flip = 0;
        uint8_t a[64], b[64];
        for (int t = 0; t < 10000; t++) {
            for (int i = 0; i < 64; i++) a[i] = (uint8_t)rnd(0, 255);
            int i = rnd(0, 63), j = rnd(0, 63);
            while (a[j] == a[i]) { j = rnd(0, 63); if (a[j] == a[i]) a[j] ^= 1; }   /* swap se kuch badalna chahiye */
            memcpy(b, a, 64); uint8_t tmp = b[i]; b[i] = b[j]; b[j] = tmp;
            miss_swap += f[m](a, 64) == f[m](b, 64);
            memcpy(b, a, 64); int bit = rnd(0, 7); j = (i + rnd(1, 63)) % 64;
            b[i] ^= (uint8_t)(1 << bit); b[j] ^= (uint8_t)(1 << bit);
            miss_flip += f[m](a, 64) == f[m](b, 64);
        }
        printf("  %-10s %12d   %12d\n", name[m], miss_swap, miss_flip);
    }
    return 0;
}
