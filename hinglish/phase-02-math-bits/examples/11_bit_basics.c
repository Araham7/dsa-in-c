/*
 * 11_bit_basics.c
 * ---------------
 * Topic : Bitwise operators aur chaar basic single-bit operations.
 *
 *   &  AND   sirf tab 1 jab dono bits 1 hon     (upyog: bits test / clear)
 *   |  OR    koi bhi bit 1 ho to 1              (upyog: bits set)
 *   ^  XOR   bits alag hon to 1                 (upyog: bits toggle)
 *   ~  NOT   har bit palat-ta hai
 *   << left shift : x << k  = x * 2^k
 *   >> right shift: x >> k  = x / 2^k (non-negative x ke liye)
 *
 * x ka bit i (right se 0 se ginti):
 *   test   : (x >> i) & 1
 *   set    : x | (1u << i)
 *   clear  : x & ~(1u << i)
 *   toggle : x ^ (1u << i)
 *
 * Bit ke kaam ke liye UNSIGNED types use karo: negatives ko shift karna ya width se >=
 * shift karna C mein undefined/implementation-defined hai.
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
    uint32_t a = 12, b = 10;           /* 1100 aur 1010 */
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

    /* Even / odd test: aakhri bit */
    for (int v = 0; v < 6; v++) printf("%d is %s\n", v, (v & 1) ? "odd" : "even");

    /* Masks: neeche ke k bits rakho = x & ((1u << k) - 1) */
    show("low 4 bits of 0xB7", 0xB7 & ((1u << 4) - 1));

    /* Operator precedence ka jaal: == & se zyada kas ke judta hai */
    assert(((x & 1) == 1));            /* (x & 1) == 1 likho, kabhi x & 1 == 1 nahi */
    return 0;
}
