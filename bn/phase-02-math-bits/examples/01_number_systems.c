/*
 * 01_number_systems.c
 * -------------------
 * বিষয় : বাইনারি, অক্টাল, হেক্সাডেসিমাল, আর ঋণাত্মক সংখ্যা কীভাবে রাখা হয়
 *         (two's complement)।
 *
 *   Decimal 13 = 1*8 + 1*4 + 0*2 + 1*1 = 1101 (binary) = D (hex) = 15 (octal)
 *
 * Two's complement (CPU কীভাবে signed int রাখে):
 *   -x  =  (~x) + 1        (সব বিট উল্টাও, তারপর 1 যোগ করো)
 *    5  = 00000101
 *   -5  = 11111011         (8-bit view)
 *   সবচেয়ে ওপরের বিট চিহ্ন বিট: 1 মানে ঋণাত্মক।
 */

#include <stdio.h>
#include <stdint.h>

/* x-এর নিচের 'bits' সংখ্যক বিট প্রিন্ট করো, সবচেয়ে গুরুত্বপূর্ণটা আগে */
void print_binary(uint32_t x, int bits)
{
    for (int i = bits - 1; i >= 0; i--) {
        putchar((x >> i) & 1 ? '1' : '0');   /* বিট i বের করো */
        if (i % 4 == 0 && i != 0) putchar('_');   /* পড়ার সুবিধায় 4-এর দল */
    }
}

/* 'base' (2..16)-এ অঙ্কের স্ট্রিংকে সংখ্যায় রূপান্তর করো */
long long from_base(const char *s, int base)
{
    long long v = 0;
    for (; *s; s++) {
        int d;
        if (*s >= '0' && *s <= '9')      d = *s - '0';
        else if (*s >= 'A' && *s <= 'F') d = *s - 'A' + 10;
        else if (*s >= 'a' && *s <= 'f') d = *s - 'a' + 10;
        else return -1;                       /* অবৈধ ক্যারেক্টার */
        if (d >= base) return -1;
        v = v * base + d;                     /* atoi-এর মতোই ধারণা, যেকোনো ভিত্তি */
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
           0x1F, 017, from_base("101", 2));  /* 0x উপসর্গ = হেক্স, শুরুর 0 = অক্টাল! */

    printf("\nfrom_base(\"FF\", 16) = %lld\n", from_base("FF", 16));
    printf("from_base(\"777\", 8) = %lld\n", from_base("777", 8));

    printf("\nTwo's complement (8-bit view):\n");
    for (int v = -3; v <= 3; v++) {
        printf("%3d = ", v);
        print_binary((uint8_t)v, 8);          /* কাস্ট নিচের 8 বিট রাখে */
        printf("\n");
    }
    int x = 5;
    printf("\n~5 + 1 = %d  (that's how -5 is formed)\n", ~x + 1);

    /* পরিসর আসে বিট সংখ্যা থেকে */
    printf("\n8-bit  signed range: %d .. %d\n", INT8_MIN, INT8_MAX);
    printf("8-bit unsigned range: 0 .. %u\n", UINT8_MAX);
    printf("32-bit signed range: %d .. %d\n", INT32_MIN, INT32_MAX);

    /* stdint.h-এর নির্দিষ্ট-প্রস্থ টাইপ: বিটের কাজে সবসময় এগুলো ব্যবহার করো */
    printf("\nsizeof(uint8_t)=%zu sizeof(uint32_t)=%zu sizeof(uint64_t)=%zu\n",
           sizeof(uint8_t), sizeof(uint32_t), sizeof(uint64_t));
    return 0;
}
