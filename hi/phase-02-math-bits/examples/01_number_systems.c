/*
 * 01_number_systems.c
 * -------------------
 * विषय : बाइनरी, ऑक्टल, हेक्साडेसिमल, और ऋणात्मक संख्याएँ कैसे रखी जाती हैं
 *         (two's complement)।
 *
 *   Decimal 13 = 1*8 + 1*4 + 0*2 + 1*1 = 1101 (binary) = D (hex) = 15 (octal)
 *
 * Two's complement (CPU signed int कैसे रखते हैं):
 *   -x  =  (~x) + 1        (सभी बिट पलटें, फिर 1 जोड़ें)
 *    5  = 00000101
 *   -5  = 11111011         (8-bit view)
 *   सबसे ऊपरी बिट चिह्न बिट है: 1 यानी ऋणात्मक।
 */

#include <stdio.h>
#include <stdint.h>

/* x के निचले 'bits' बिट प्रिंट करें, सबसे महत्वपूर्ण पहले */
void print_binary(uint32_t x, int bits)
{
    for (int i = bits - 1; i >= 0; i--) {
        putchar((x >> i) & 1 ? '1' : '0');   /* बिट i निकालें */
        if (i % 4 == 0 && i != 0) putchar('_');   /* पढ़ने में आसानी के लिए 4 के समूह */
    }
}

/* 'base' (2..16) में अंकों की स्ट्रिंग को संख्या में बदलें */
long long from_base(const char *s, int base)
{
    long long v = 0;
    for (; *s; s++) {
        int d;
        if (*s >= '0' && *s <= '9')      d = *s - '0';
        else if (*s >= 'A' && *s <= 'F') d = *s - 'A' + 10;
        else if (*s >= 'a' && *s <= 'f') d = *s - 'a' + 10;
        else return -1;                       /* अमान्य कैरेक्टर */
        if (d >= base) return -1;
        v = v * base + d;                     /* atoi जैसा ही विचार, कोई भी आधार */
    }
    return v;
}

int main(void)
{
    int n = 13;
    printf("13 in binary : "); print_binary(n, 8); printf("\n");
    printf("13 in octal  : %o\n", n);        /* %o = octal       */
    printf("13 in hex    : %X\n", n);        /* %X = uppercase hex */
    printf("0x1F = %d, 017 = %d, 0b101 needs C23 so we use from_base: %lld\n",
           0x1F, 017, from_base("101", 2));  /* 0x उपसर्ग = हेक्स, शुरू का 0 = ऑक्टल! */

    printf("\nfrom_base(\"FF\", 16) = %lld\n", from_base("FF", 16));
    printf("from_base(\"777\", 8) = %lld\n", from_base("777", 8));

    printf("\nTwo's complement (8-bit view):\n");
    for (int v = -3; v <= 3; v++) {
        printf("%3d = ", v);
        print_binary((uint8_t)v, 8);          /* कास्ट निचले 8 बिट रखता है */
        printf("\n");
    }
    int x = 5;
    printf("\n~5 + 1 = %d  (that's how -5 is formed)\n", ~x + 1);

    /* सीमाएँ बिट संख्या से आती हैं */
    printf("\n8-bit  signed range: %d .. %d\n", INT8_MIN, INT8_MAX);
    printf("8-bit unsigned range: 0 .. %u\n", UINT8_MAX);
    printf("32-bit signed range: %d .. %d\n", INT32_MIN, INT32_MAX);

    /* stdint.h के निश्चित-चौड़ाई टाइप: बिट के काम के लिए हमेशा इन्हें इस्तेमाल करें */
    printf("\nsizeof(uint8_t)=%zu sizeof(uint32_t)=%zu sizeof(uint64_t)=%zu\n",
           sizeof(uint8_t), sizeof(uint32_t), sizeof(uint64_t));
    return 0;
}
