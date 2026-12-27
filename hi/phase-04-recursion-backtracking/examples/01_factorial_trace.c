/*
 * 01_factorial_trace.c
 * --------------------
 * विषय : Recursive फ़ंक्शन चलने पर असल में क्या होता है।
 *
 * हर recursive फ़ंक्शन को चाहिए:
 *   1. BASE CASE      - सीधा उत्तर दिया गया छोटा इनपुट (recursion रोकता है)
 *   2. RECURSIVE CASE - उसी समस्या का छोटा संस्करण हल करें, फिर उसका उपयोग करें
 *
 *   fact(n) = 1                  अगर n <= 1    (base case)
 *           = n * fact(n - 1)    वरना          (recursive case)
 *
 * हम हर call को indentation = depth के साथ प्रिंट करते हैं, ताकि आप call stack को
 * बढ़ते (calls नीचे जाते हुए) और घटते (returns ऊपर आते हुए) देख सकें।
 */

#include <stdio.h>
#include <assert.h>

long long fact(int n, int depth)
{
    printf("%*scall fact(%d)\n", depth * 4, "", n);           /* depth के अनुसार indent */
    if (n <= 1) {
        printf("%*sbase case -> return 1\n", depth * 4, "");
        return 1;
    }
    long long smaller = fact(n - 1, depth + 1);               /* भरोसा रखें यह काम करता है */
    long long result = n * smaller;
    printf("%*sreturn %d * %lld = %lld\n", depth * 4, "", n, smaller, result);
    return result;
}

/* Trace किए बिना, फ़ंक्शन बस तीन पंक्तियों का है: */
long long factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }

int main(void)
{
    long long r = fact(4, 0);
    printf("\nfact(4) = %lld\n", r);
    assert(r == 24);
    for (int i = 0; i <= 20; i++) {
        long long it = 1;
        for (int k = 2; k <= i; k++) it *= k;
        assert(factorial(i) == it);        /* recursive == iterative */
    }
    return 0;
}
