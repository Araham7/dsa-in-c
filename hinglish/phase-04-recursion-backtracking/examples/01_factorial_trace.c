/*
 * 01_factorial_trace.c
 * --------------------
 * Topic : Recursive function chalne par asal mein kya hota hai.
 *
 * Har recursive function ko chahiye:
 *   1. BASE CASE      - seedha jawab diya gaya chhota input (recursion rokta hai)
 *   2. RECURSIVE CASE - usi problem ka CHHOTA version hal karo, phir use use karo
 *
 *   fact(n) = 1                  agar n <= 1   (base case)
 *           = n * fact(n - 1)    warna         (recursive case)
 *
 * Hum har call ko indentation = depth ke saath print karte hain, taaki aap call stack ko
 * badhte (calls neeche jaate hue) aur ghatte (returns upar aate hue) DEKH sako.
 */

#include <stdio.h>
#include <assert.h>

long long fact(int n, int depth)
{
    printf("%*scall fact(%d)\n", depth * 4, "", n);           /* depth ke hisaab se indent */
    if (n <= 1) {
        printf("%*sbase case -> return 1\n", depth * 4, "");
        return 1;
    }
    long long smaller = fact(n - 1, depth + 1);               /* bharosa rakho ye kaam karta hai */
    long long result = n * smaller;
    printf("%*sreturn %d * %lld = %lld\n", depth * 4, "", n, smaller, result);
    return result;
}

/* Trace kiye bina, function bas teen lines ka hai: */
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
