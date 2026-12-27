/*
 * 01_number_systems.c
 * -------------------
 * Topic : Binary, octal, hexadecimal, and how negative numbers are stored
 *         (two's complement).
 *
 *   Decimal 13 = 1*8 + 1*4 + 0*2 + 1*1 = 1101 (binary) = D (hex) = 15 (octal)
 *
 * Two's complement (how CPUs store signed ints):
 *   -x  =  (~x) + 1        (flip all bits, then add 1)
 *    5  = 00000101
 *   -5  = 11111011         (8-bit view)
 *   The highest bit is the SIGN bit: 1 means negative.
 */

#include <stdio.h>
#include <stdint.h>

/* Print the lowest 'bits' bits of x, most significant first */
void print_binary(uint32_t x, int bits)
{
    for (int i = bits - 1; i >= 0; i--) {
        putchar((x >> i) & 1 ? '1' : '0');   /* extract bit i */
        if (i % 4 == 0 && i != 0) putchar('_');   /* group by 4 for readability */
    }
}

/* Convert a string of digits in 'base' (2..16) to a number */
long long from_base(const char *s, int base)
{
    long long v = 0;
    for (; *s; s++) {
        int d;
        if (*s >= '0' && *s <= '9')      d = *s - '0';
        else if (*s >= 'A' && *s <= 'F') d = *s - 'A' + 10;
        else if (*s >= 'a' && *s <= 'f') d = *s - 'a' + 10;
        else return -1;                       /* invalid character */
        if (d >= base) return -1;
        v = v * base + d;                     /* same idea as atoi, any base */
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
           0x1F, 017, from_base("101", 2));  /* 0x prefix = hex, leading 0 = octal! */

    printf("\nfrom_base(\"FF\", 16) = %lld\n", from_base("FF", 16));
    printf("from_base(\"777\", 8) = %lld\n", from_base("777", 8));

    printf("\nTwo's complement (8-bit view):\n");
    for (int v = -3; v <= 3; v++) {
        printf("%3d = ", v);
        print_binary((uint8_t)v, 8);          /* cast keeps the low 8 bits */
        printf("\n");
    }
    int x = 5;
    printf("\n~5 + 1 = %d  (that's how -5 is formed)\n", ~x + 1);

    /* Ranges follow from the bit count */
    printf("\n8-bit  signed range: %d .. %d\n", INT8_MIN, INT8_MAX);
    printf("8-bit unsigned range: 0 .. %u\n", UINT8_MAX);
    printf("32-bit signed range: %d .. %d\n", INT32_MIN, INT32_MAX);

    /* Fixed-width types from stdint.h: always use them for bit work */
    printf("\nsizeof(uint8_t)=%zu sizeof(uint32_t)=%zu sizeof(uint64_t)=%zu\n",
           sizeof(uint8_t), sizeof(uint32_t), sizeof(uint64_t));
    return 0;
}
