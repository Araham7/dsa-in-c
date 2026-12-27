/*
 * 02_types_sizeof.c
 * -----------------
 * বিষয় : ডেটা টাইপ, প্রতিটি কত বাইট নেয়, আর তাদের পরিসর।
 *
 * DSA-র জন্য কেন জরুরি:
 *   - ডেটা স্ট্রাকচারের মেমরি = (এলিমেন্টের সংখ্যা) * (এলিমেন্টের আকার)।
 *   - int না long long বাছাই ঠিক করে বড় যোগফল ওভারফ্লো হবে কিনা।
 */

#include <stdio.h>
#include <limits.h>   /* INT_MAX, INT_MIN, LLONG_MAX ...  */
#include <float.h>    /* DBL_MAX ...                      */

int main(void)
{
    /* sizeof(type) বাইটে আকার দেয়। ফলের টাইপ size_t -> %zu দিয়ে প্রিন্ট করো */
    printf("char        : %zu byte\n",  sizeof(char));       /* সবসময় 1             */
    printf("short       : %zu bytes\n", sizeof(short));      /* সাধারণত 2            */
    printf("int         : %zu bytes\n", sizeof(int));        /* সাধারণত 4            */
    printf("long        : %zu bytes\n", sizeof(long));       /* 64-bit Linux-এ 8    */
    printf("long long   : %zu bytes\n", sizeof(long long));  /* অন্তত 8           */
    printf("float       : %zu bytes\n", sizeof(float));      /* 4                    */
    printf("double      : %zu bytes\n", sizeof(double));     /* 8                    */
    printf("int pointer : %zu bytes\n", sizeof(int *));      /* 64-bit মেশিনে 8  */

    printf("\nRanges:\n");
    printf("INT_MIN   = %d\n",   INT_MIN);
    printf("INT_MAX   = %d\n",   INT_MAX);
    printf("LLONG_MAX = %lld\n", LLONG_MAX);   /* long long-এর জন্য %lld */
    printf("UINT_MAX  = %u\n",   UINT_MAX);    /* unsigned int-এর জন্য %u */

    /* ---- Overflow demo ---- */
    int a = 2000000000, b = 2000000000;
    /* a + b int ওভারফ্লো করবে (অসংজ্ঞায়িত আচরণ), তাই আমরা
       যোগ করার আগে long long-এ রূপান্তর করি। */
    long long safe = (long long)a + b;
    printf("\n(long long)a + b = %lld  (correct)\n", safe);

    /* ---- Integer division gotcha ---- */
    printf("7 / 2   = %d   (integer division drops the fraction)\n", 7 / 2);
    printf("7 %% 2   = %d   (%% gives the remainder)\n", 7 % 2);   /* %% একটি % প্রিন্ট করে */
    printf("7.0 / 2 = %.1f (one side is double -> real division)\n", 7.0 / 2);

    return 0;
}
