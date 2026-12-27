/*
 * 13_xor_tricks.c
 * ---------------
 * विषय : XOR के गुण और उनसे हल होने वाले प्रसिद्ध प्रश्न।
 *
 *   x ^ 0 = x          x ^ x = 0
 *   क्रमविनिमेय और साहचर्य: क्रम मायने नहीं रखता
 *   => सूची का XOR हर उस मान को रद्द करता है जो सम बार आता है।
 *
 * उपयोग:
 *   1. single number: हर मान दो बार आता है एक को छोड़कर -> सब XOR करें
 *   2. 0..n में अनुपस्थित संख्या -> सभी इंडेक्स और मान XOR करें
 *   3. बिना temp के स्वैप (जिज्ञासा, तेज़ नहीं)
 *   4. 1..n के XOR में आवर्त-4 पैटर्न है: n, 1, n+1, 0
 */

#include <stdio.h>
#include <assert.h>

int single_number(const int *a, int n)
{
    int x = 0;
    for (int i = 0; i < n; i++) x ^= a[i];   /* जोड़ियाँ रद्द हो जाती हैं */
    return x;
}

int missing_number(const int *a, int n)      /* a में 0..n से n अलग मान हैं */
{
    int x = n;
    for (int i = 0; i < n; i++) x ^= i ^ a[i];
    return x;
}

unsigned xor_1_to_n(unsigned n)
{
    switch (n % 4) {
    case 0: return n;
    case 1: return 1;
    case 2: return n + 1;
    default: return 0;
    }
}

int main(void)
{
    int a[] = {4, 1, 2, 1, 2};
    printf("single number in {4,1,2,1,2} = %d\n", single_number(a, 5));

    int b[] = {3, 0, 1};                     /* 0..3 जिसमें 2 अनुपस्थित */
    printf("missing number in {3,0,1} = %d\n", missing_number(b, 3));

    int x = 7, y = 9;
    x ^= y; y ^= x; x ^= y;
    printf("XOR swap: x=%d y=%d\n", x, y);

    unsigned acc = 0;
    for (unsigned n = 1; n <= 1000; n++) {
        acc ^= n;
        assert(acc == xor_1_to_n(n));
    }
    printf("xor(1..1000) = %u by formula\n", xor_1_to_n(1000));
    return 0;
}
