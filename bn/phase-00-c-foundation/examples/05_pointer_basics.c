/*
 * 05_pointer_basics.c
 * -------------------
 * বিষয় : পয়েন্টার কী: একটি ভেরিয়েবল যা মেমরি ঠিকানা রাখে।
 *
 *   int x = 42;          int *p = &x;
 *
 *   address 1000         address 2000
 *   +--------+           +--------+
 *   |   42   |  <------- |  1000  |
 *   +--------+           +--------+
 *       x                    p
 *
 *   &x  -> "x-এর ঠিকানা"             = 1000
 *   p   -> p-তে রাখা মান             = 1000
 *   *p  -> "ঠিকানা p-তে মান"         = 42   (একে DEREFERENCING বলে)
 *   &p  -> p-এর নিজের ঠিকানা         = 2000
 */

#include <stdio.h>

int main(void)
{
    int x = 42;
    int *p = &x;              /* p হলো "int-এর পয়েন্টার", x-এর ঠিকানা দিয়ে ইনিশিয়ালাইজ করা */

    printf("x   = %d\n", x);
    printf("&x  = %p\n", (void *)&x);    /* %p ঠিকানা প্রিন্ট করে; void*-এ কাস্ট করো */
    printf("p   = %p   (same as &x)\n", (void *)p);
    printf("*p  = %d   (value at that address)\n", *p);
    printf("&p  = %p   (p has its own address)\n", (void *)&p);

    *p = 100;                 /* পয়েন্টারের মাধ্যমে লিখলে x বদলায় */
    printf("after *p = 100, x = %d\n", x);

    /* পয়েন্টারকে অন্য ভেরিয়েবলের দিকে ঘোরানো যায় */
    int y = 7;
    p = &y;
    printf("p now points to y, *p = %d\n", *p);

    /* NULL পয়েন্টার: "কিছুই নির্দেশ করে না"। নিরাপদ 'ফাঁকা' মান হিসেবে ব্যবহার করো। */
    int *q = NULL;
    if (q == NULL)
        printf("q is NULL, so we must NOT dereference it (*q would crash)\n");

    /* ভিন্ন টাইপের পয়েন্টার: টাইপ কম্পাইলারকে বলে dereference করার সময়
       কত বাইট পড়তে হবে। */
    double d = 3.14;
    double *pd = &d;
    char c = 'Z';
    char *pc = &c;
    printf("*pd = %.2f, *pc = %c\n", *pd, *pc);
    printf("sizeof(pd)=%zu sizeof(pc)=%zu  (all pointers same size on a machine)\n",
           sizeof(pd), sizeof(pc));

    return 0;
}
