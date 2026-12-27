/* Problem 01: f(n) = 3n^2 + 5n + 2. Find constants c and n0 that prove f = O(n^2).
 *             Then find a TIGHTER pair with c = 4, and show c = 3 never works.
 *
 * Proof 1 (loose): for n >= 1, 5n <= 5n^2 and 2 <= 2n^2, so f(n) <= 10n^2.  c=10, n0=1.
 * Proof 2 (tight): 3n^2+5n+2 <= 4n^2  <=>  n^2 - 5n - 2 >= 0  <=>  n >= 5.37  -> c=4, n0=6.
 * c = 3 fails   : 3n^2+5n+2 <= 3n^2 would need 5n+2 <= 0, false for every n >= 1.
 * Here we CHECK these claims numerically (a check, not a proof!).
 */
#include <stdio.h>
#include <assert.h>

static long long f(long long n) { return 3 * n * n + 5 * n + 2; }

int main(void)
{
    for (long long n = 1; n <= 1000000; n++)
        assert(f(n) <= 10 * n * n);                 /* c = 10, n0 = 1 */

    assert(f(5) > 4 * 5 * 5);                       /* n = 5 is still too small for c = 4 */
    for (long long n = 6; n <= 1000000; n++)
        assert(f(n) <= 4 * n * n);                  /* c = 4, n0 = 6 */

    for (long long n = 1; n <= 1000000; n++)
        assert(f(n) > 3 * n * n);                   /* c = 3 never works */

    /* the ratio f(n)/n^2 approaches 3 (the leading coefficient) */
    for (long long n = 10; n <= 1000000; n *= 10)
        printf("n=%8lld  f(n)/n^2 = %.6f\n", n, (double)f(n) / ((double)n * n));
    printf("p01 OK\n");
    return 0;
}
