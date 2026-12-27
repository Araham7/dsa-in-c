/* उदाहरण 18: ERROR DETECTION के लिए hashes - checksums और CRC-32।
 *
 * Hashing जैसा ही विचार (बड़ा डेटा -> छोटी संख्या), अलग लक्ष्य: UART frame,
 * flash image, network packet या ZIP file में ख़राब डेटा पकड़ना।
 *   - bytes का योग (mod 256)   : बदले हुए bytes और कई errors चूक जाता है
 *   - bytes का XOR             : समान bit में कोई भी सम संख्या के flips चूक जाता है
 *   - Fletcher-16              : position को समझता है (दो चलते योग)
 *   - CRC-32 (IEEE, poly 0xEDB88320 reflected): 32 bits तक के सभी burst errors पकड़ता है,
 *                                Ethernet, ZIP, PNG इस्तेमाल करते हैं। Table-driven: हर byte पर 1 lookup।
 * Security के लिए नहीं: कोई भी CRC जाली बना सकता है। उसके लिए SHA-256 (cryptographic hash) इस्तेमाल करें।
 *
 * हम CRC-32("123456789") == 0xCBF43926 (standard check मान) जाँचते हैं और
 * गिनते हैं कि हर तरीका कितने random single-swap / double-flip corruptions चूक जाता है।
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
            while (a[j] == a[i]) { j = rnd(0, 63); if (a[j] == a[i]) a[j] ^= 1; }   /* swap से कुछ बदलना चाहिए */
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
