/*
 * 11_bit_basics.c
 * ---------------
 * বিষয় : বিটওয়াইজ অপারেটর আর চারটি মৌলিক একক-বিট অপারেশন।
 *
 *   &  AND   শুধু দুটো বিটই 1 হলে 1            (ব্যবহার: বিট test / clear)
 *   |  OR    যেকোনো বিট 1 হলে 1                (ব্যবহার: বিট set)
 *   ^  XOR   বিট আলাদা হলে 1                   (ব্যবহার: বিট toggle)
 *   ~  NOT   প্রতিটি বিট উল্টায়
 *   << left shift : x << k  = x * 2^k
 *   >> right shift: x >> k  = x / 2^k (অঋণাত্মক x-এ)
 *
 * x-এর বিট i (ডান থেকে 0 থেকে গণনা):
 *   test   : (x >> i) & 1
 *   set    : x | (1u << i)
 *   clear  : x & ~(1u << i)
 *   toggle : x ^ (1u << i)
 *
 * বিটের কাজে UNSIGNED টাইপ ব্যবহার করো: ঋণাত্মক শিফট করা বা প্রস্থের >=
 * শিফট করা C-তে অসংজ্ঞায়িত/implementation-defined।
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
    uint32_t a = 12, b = 10;           /* 1100 আর 1010 */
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

    /* জোড় / বিজোড় পরীক্ষা: শেষ বিট */
    for (int v = 0; v < 6; v++) printf("%d is %s\n", v, (v & 1) ? "odd" : "even");

    /* মাস্ক: নিচের k বিট রাখো = x & ((1u << k) - 1) */
    show("low 4 bits of 0xB7", 0xB7 & ((1u << 4) - 1));

    /* অপারেটর অগ্রাধিকারের ফাঁদ: == &-এর চেয়ে শক্তভাবে যুক্ত */
    assert(((x & 1) == 1));            /* (x & 1) == 1 লেখো, কখনো x & 1 == 1 নয় */
    return 0;
}
