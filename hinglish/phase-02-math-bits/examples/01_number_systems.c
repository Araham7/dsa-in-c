/*
 * 01_number_systems.c
 * -------------------
 * Topic : Binary, octal, hexadecimal, aur negative numbers kaise store hote hain
 *         (two's complement).
 *
 *   Decimal 13 = 1*8 + 1*4 + 0*2 + 1*1 = 1101 (binary) = D (hex) = 15 (octal)
 *
 * Two's complement (CPUs signed ints kaise store karte hain):
 *   -x  =  (~x) + 1        (saare bits palto, phir 1 jodo)
 *    5  = 00000101
 *   -5  = 11111011         (8-bit view)
 *   Sabse upar ka bit SIGN bit hai: 1 matlab negative.
 */

#include <stdio.h>
#include <stdint.h>

/* x ke neeche ke 'bits' bits print karo, sabse significant pehle */
void print_binary(uint32_t x, int bits)
{
    for (int i = bits - 1; i >= 0; i--) {
        putchar((x >> i) & 1 ? '1' : '0');   /* bit i nikaalo */
        if (i % 4 == 0 && i != 0) putchar('_');   /* padhne mein aasaani ke liye 4 ke group */
    }
}

/* 'base' (2..16) mein digits ki string ko number mein badlo */
long long from_base(const char *s, int base)
{
    long long v = 0;
    for (; *s; s++) {
        int d;
        if (*s >= '0' && *s <= '9')      d = *s - '0';
        else if (*s >= 'A' && *s <= 'F') d = *s - 'A' + 10;
        else if (*s >= 'a' && *s <= 'f') d = *s - 'a' + 10;
        else return -1;                       /* galat character */
        if (d >= base) return -1;
        v = v * base + d;                     /* atoi jaisa hi idea, koi bhi base */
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
           0x1F, 017, from_base("101", 2));  /* 0x prefix = hex, shuru ka 0 = octal! */

    printf("\nfrom_base(\"FF\", 16) = %lld\n", from_base("FF", 16));
    printf("from_base(\"777\", 8) = %lld\n", from_base("777", 8));

    printf("\nTwo's complement (8-bit view):\n");
    for (int v = -3; v <= 3; v++) {
        printf("%3d = ", v);
        print_binary((uint8_t)v, 8);          /* cast neeche ke 8 bits rakhta hai */
        printf("\n");
    }
    int x = 5;
    printf("\n~5 + 1 = %d  (that's how -5 is formed)\n", ~x + 1);

    /* Ranges bit count se aati hain */
    printf("\n8-bit  signed range: %d .. %d\n", INT8_MIN, INT8_MAX);
    printf("8-bit unsigned range: 0 .. %u\n", UINT8_MAX);
    printf("32-bit signed range: %d .. %d\n", INT32_MIN, INT32_MAX);

    /* stdint.h ke fixed-width types: bit ke kaam ke liye hamesha inhe use karo */
    printf("\nsizeof(uint8_t)=%zu sizeof(uint32_t)=%zu sizeof(uint64_t)=%zu\n",
           sizeof(uint8_t), sizeof(uint32_t), sizeof(uint64_t));
    return 0;
}
