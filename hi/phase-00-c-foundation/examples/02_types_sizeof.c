/*
 * 02_types_sizeof.c
 * -----------------
 * विषय : डेटा टाइप, हर एक कितने बाइट लेता है, और उनकी सीमा।
 *
 * DSA के लिए क्यों ज़रूरी:
 *   - डेटा स्ट्रक्चर की मेमोरी = (एलिमेंटों की संख्या) * (एलिमेंट का आकार)।
 *   - int बनाम long long चुनने से तय होता है कि बड़ा योग ओवरफ़्लो होगा या नहीं।
 */

#include <stdio.h>
#include <limits.h>   /* INT_MAX, INT_MIN, LLONG_MAX ...  */
#include <float.h>    /* DBL_MAX ...                      */

int main(void)
{
    /* sizeof(type) बाइट में आकार देता है। परिणाम का टाइप size_t है -> %zu से प्रिंट करें */
    printf("char        : %zu byte\n",  sizeof(char));       /* हमेशा 1             */
    printf("short       : %zu bytes\n", sizeof(short));      /* आम तौर पर 2            */
    printf("int         : %zu bytes\n", sizeof(int));        /* आम तौर पर 4            */
    printf("long        : %zu bytes\n", sizeof(long));       /* 64-bit Linux पर 8    */
    printf("long long   : %zu bytes\n", sizeof(long long));  /* कम से कम 8           */
    printf("float       : %zu bytes\n", sizeof(float));      /* 4                    */
    printf("double      : %zu bytes\n", sizeof(double));     /* 8                    */
    printf("int pointer : %zu bytes\n", sizeof(int *));      /* 64-bit मशीन पर 8  */

    printf("\nRanges:\n");
    printf("INT_MIN   = %d\n",   INT_MIN);
    printf("INT_MAX   = %d\n",   INT_MAX);
    printf("LLONG_MAX = %lld\n", LLONG_MAX);   /* long long के लिए %lld */
    printf("UINT_MAX  = %u\n",   UINT_MAX);    /* unsigned int के लिए %u */

    /* ---- Overflow demo ---- */
    int a = 2000000000, b = 2000000000;
    /* a + b int को ओवरफ़्लो कर देगा (अपरिभाषित व्यवहार), इसलिए हम
       जोड़ने से पहले long long में बदलते हैं। */
    long long safe = (long long)a + b;
    printf("\n(long long)a + b = %lld  (correct)\n", safe);

    /* ---- Integer division gotcha ---- */
    printf("7 / 2   = %d   (integer division drops the fraction)\n", 7 / 2);
    printf("7 %% 2   = %d   (%% gives the remainder)\n", 7 % 2);   /* %% एक % प्रिंट करता है */
    printf("7.0 / 2 = %.1f (one side is double -> real division)\n", 7.0 / 2);

    return 0;
}
