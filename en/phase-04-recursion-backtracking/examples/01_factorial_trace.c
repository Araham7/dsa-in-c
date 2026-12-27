/*
 * 01_factorial_trace.c
 * --------------------
 * Topic : What actually happens when a recursive function runs.
 *
 * Every recursive function needs:
 *   1. BASE CASE      - a small input answered directly (stops the recursion)
 *   2. RECURSIVE CASE - solve a SMALLER version of the same problem, then use it
 *
 *   fact(n) = 1                  if n <= 1     (base case)
 *           = n * fact(n - 1)    otherwise     (recursive case)
 *
 * We print each call with indentation = depth, so you can SEE the call stack
 * grow (calls going down) and shrink (returns coming back up).
 */

#include <stdio.h>
#include <assert.h>

long long fact(int n, int depth)
{
    printf("%*scall fact(%d)\n", depth * 4, "", n);           /* indent by depth */
    if (n <= 1) {
        printf("%*sbase case -> return 1\n", depth * 4, "");
        return 1;
    }
    long long smaller = fact(n - 1, depth + 1);               /* trust it works */
    long long result = n * smaller;
    printf("%*sreturn %d * %lld = %lld\n", depth * 4, "", n, smaller, result);
    return result;
}

/* Without tracing, the function is just three lines: */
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
