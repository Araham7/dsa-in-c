/*
 * 11_bit_basics.c
 * ---------------
 * Topic : Bitwise operators and the four basic single-bit operations.
 *
 *   &  AND   1 only if both bits are 1     (use: test / clear bits)
 *   |  OR    1 if any bit is 1             (use: set bits)
 *   ^  XOR   1 if the bits differ          (use: toggle bits)
 *   ~  NOT   flips every bit
 *   << left shift : x << k  = x * 2^k
 *   >> right shift: x >> k  = x / 2^k (for non-negative x)
 *
 * Bit i (counting from 0 at the right) of x:
 *   test   : (x >> i) & 1
 *   set    : x | (1u << i)
 *   clear  : x & ~(1u << i)
 *   toggle : x ^ (1u << i)
 *
 * Use UNSIGNED types for bit work: shifting negatives or shifting by >= the
 * width is undefined/implementation-defined in C.
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

void show(const char *label, uint32_t x)
{
    printf("%-22s ", label);
    for (int i = 7; i >= 0; i--) putchar((x >> i) & 1 ? '1' : '0');
    printf("  (%u)\n", x);
}

int  test_bit(uint32_t x, int i)        { return (x >> i) & 1u; }
uint32_t set_bit(uint32_t x, int i)     { return x | (1u << i); }
uint32_t clear_bit(uint32_t x, int i)   { return x & ~(1u << i); }
uint32_t toggle_bit(uint32_t x, int i)  { return x ^ (1u << i); }

int main(void)
{
    uint32_t a = 12, b = 10;           /* 1100 and 1010 */
    show("a", a);
    show("b", b);
    show("a & b", a & b);              /* 1000 = 8  */
    show("a | b", a | b);              /* 1110 = 14 */
    show("a ^ b", a ^ b);              /* 0110 = 6  */
    show("~a (low 8 bits)", ~a & 0xFF);
    show("a << 2  (a*4)", a << 2);
    show("a >> 2  (a/4)", a >> 2);

    uint32_t x = 0x29;                 /* 0010 1001 */
    printf("\nx = 0x29\n");
    show("x", x);
    printf("bit 3 of x = %d, bit 2 of x = %d\n", test_bit(x, 3), test_bit(x, 2));
    show("set bit 2", set_bit(x, 2));
    show("clear bit 5", clear_bit(x, 5));
    show("toggle bit 0", toggle_bit(x, 0));

    /* Even / odd test: last bit */
    for (int v = 0; v < 6; v++) printf("%d is %s\n", v, (v & 1) ? "odd" : "even");

    /* Masks: keep the low k bits = x & ((1u << k) - 1) */
    show("low 4 bits of 0xB7", 0xB7 & ((1u << 4) - 1));

    /* Operator precedence trap: == binds tighter than & */
    assert(((x & 1) == 1));            /* write (x & 1) == 1, never x & 1 == 1 */
    return 0;
}
