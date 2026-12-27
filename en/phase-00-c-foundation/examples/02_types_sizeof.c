/*
 * 02_types_sizeof.c
 * -----------------
 * Topic : Data types, how many bytes each one uses, and their ranges.
 *
 * Why it matters for DSA:
 *   - Memory used by a data structure = (number of elements) * (size of element).
 *   - Choosing int vs long long decides whether a big sum OVERFLOWS.
 */

#include <stdio.h>
#include <limits.h>   /* INT_MAX, INT_MIN, LLONG_MAX ...  */
#include <float.h>    /* DBL_MAX ...                      */

int main(void)
{
    /* sizeof(type) gives the size in BYTES. The result type is size_t -> print with %zu */
    printf("char        : %zu byte\n",  sizeof(char));       /* always 1             */
    printf("short       : %zu bytes\n", sizeof(short));      /* usually 2            */
    printf("int         : %zu bytes\n", sizeof(int));        /* usually 4            */
    printf("long        : %zu bytes\n", sizeof(long));       /* 8 on 64-bit Linux    */
    printf("long long   : %zu bytes\n", sizeof(long long));  /* at least 8           */
    printf("float       : %zu bytes\n", sizeof(float));      /* 4                    */
    printf("double      : %zu bytes\n", sizeof(double));     /* 8                    */
    printf("int pointer : %zu bytes\n", sizeof(int *));      /* 8 on 64-bit machine  */

    printf("\nRanges:\n");
    printf("INT_MIN   = %d\n",   INT_MIN);
    printf("INT_MAX   = %d\n",   INT_MAX);
    printf("LLONG_MAX = %lld\n", LLONG_MAX);   /* %lld for long long */
    printf("UINT_MAX  = %u\n",   UINT_MAX);    /* %u for unsigned int */

    /* ---- Overflow demo ---- */
    int a = 2000000000, b = 2000000000;
    /* a + b would overflow an int (undefined behaviour), so we
       convert to long long BEFORE adding. */
    long long safe = (long long)a + b;
    printf("\n(long long)a + b = %lld  (correct)\n", safe);

    /* ---- Integer division gotcha ---- */
    printf("7 / 2   = %d   (integer division drops the fraction)\n", 7 / 2);
    printf("7 %% 2   = %d   (%% gives the remainder)\n", 7 % 2);   /* %% prints a % */
    printf("7.0 / 2 = %.1f (one side is double -> real division)\n", 7.0 / 2);

    return 0;
}
