/*
 * 02_types_sizeof.c
 * -----------------
 * Topic : Data types, har ek kitne bytes leta hai, aur unki range.
 *
 * DSA ke liye kyun zaruri:
 *   - Data structure ki memory = (elements ki sankhya) * (element ka size).
 *   - int vs long long chunne se tay hota hai ki bada sum OVERFLOW hoga ya nahi.
 */

#include <stdio.h>
#include <limits.h>   /* INT_MAX, INT_MIN, LLONG_MAX ...  */
#include <float.h>    /* DBL_MAX ...                      */

int main(void)
{
    /* sizeof(type) BYTES mein size deta hai. Result ka type size_t hai -> %zu se print karo */
    printf("char        : %zu byte\n",  sizeof(char));       /* hamesha 1             */
    printf("short       : %zu bytes\n", sizeof(short));      /* aam taur par 2            */
    printf("int         : %zu bytes\n", sizeof(int));        /* aam taur par 4            */
    printf("long        : %zu bytes\n", sizeof(long));       /* 64-bit Linux par 8    */
    printf("long long   : %zu bytes\n", sizeof(long long));  /* kam se kam 8           */
    printf("float       : %zu bytes\n", sizeof(float));      /* 4                    */
    printf("double      : %zu bytes\n", sizeof(double));     /* 8                    */
    printf("int pointer : %zu bytes\n", sizeof(int *));      /* 64-bit machine par 8  */

    printf("\nRanges:\n");
    printf("INT_MIN   = %d\n",   INT_MIN);
    printf("INT_MAX   = %d\n",   INT_MAX);
    printf("LLONG_MAX = %lld\n", LLONG_MAX);   /* long long ke liye %lld */
    printf("UINT_MAX  = %u\n",   UINT_MAX);    /* unsigned int ke liye %u */

    /* ---- Overflow demo ---- */
    int a = 2000000000, b = 2000000000;
    /* a + b int ko overflow kar dega (undefined behaviour), isliye hum
       jodne se PEHLE long long mein badalte hain. */
    long long safe = (long long)a + b;
    printf("\n(long long)a + b = %lld  (correct)\n", safe);

    /* ---- Integer division gotcha ---- */
    printf("7 / 2   = %d   (integer division drops the fraction)\n", 7 / 2);
    printf("7 %% 2   = %d   (%% gives the remainder)\n", 7 % 2);   /* %% ek % print karta hai */
    printf("7.0 / 2 = %.1f (one side is double -> real division)\n", 7.0 / 2);

    return 0;
}
