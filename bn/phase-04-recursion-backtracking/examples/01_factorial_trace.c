/*
 * 01_factorial_trace.c
 * --------------------
 * বিষয় : Recursive ফাংশন চললে আসলে কী হয়।
 *
 * প্রতিটি recursive ফাংশনের দরকার:
 *   1. BASE CASE      - সরাসরি উত্তর দেওয়া ছোট ইনপুট (recursion থামায়)
 *   2. RECURSIVE CASE - একই সমস্যার ছোট সংস্করণ সমাধান করো, তারপর তা ব্যবহার করো
 *
 *   fact(n) = 1                  যদি n <= 1    (base case)
 *           = n * fact(n - 1)    নইলে          (recursive case)
 *
 * আমরা প্রতিটি call indentation = depth সহ প্রিন্ট করি, যাতে তুমি call stack-কে
 * বাড়তে (call নিচে যাচ্ছে) আর কমতে (return ওপরে আসছে) দেখতে পাও।
 */

#include <stdio.h>
#include <assert.h>

long long fact(int n, int depth)
{
    printf("%*scall fact(%d)\n", depth * 4, "", n);           /* depth অনুযায়ী indent */
    if (n <= 1) {
        printf("%*sbase case -> return 1\n", depth * 4, "");
        return 1;
    }
    long long smaller = fact(n - 1, depth + 1);               /* ভরসা রাখো এটা কাজ করে */
    long long result = n * smaller;
    printf("%*sreturn %d * %lld = %lld\n", depth * 4, "", n, smaller, result);
    return result;
}

/* Trace না করলে ফাংশনটি মাত্র তিন লাইনের: */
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
