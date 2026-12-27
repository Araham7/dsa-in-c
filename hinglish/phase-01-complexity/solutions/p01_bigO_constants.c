/* Problem 01: f(n) = 3n^2 + 5n + 2. Aise constants c aur n0 dhoondho jo f = O(n^2) saabit karein.
 *             Phir c = 4 ke saath KASI jodi dhoondho, aur dikhao c = 3 kabhi kaam nahi karta.
 *
 * Proof 1 (dheela): n >= 1 ke liye, 5n <= 5n^2 aur 2 <= 2n^2, isliye f(n) <= 10n^2.  c=10, n0=1.
 * Proof 2 (kasa): 3n^2+5n+2 <= 4n^2  <=>  n^2 - 5n - 2 >= 0  <=>  n >= 5.37  -> c=4, n0=6.
 * c = 3 fail    : 3n^2+5n+2 <= 3n^2 ke liye 5n+2 <= 0 chahiye, har n >= 1 ke liye galat.
 * Yahan hum in daavon ko numerically CHECK karte hain (ek jaanch, proof nahi!).
 */
#include <stdio.h>
#include <assert.h>

static long long f(long long n) { return 3 * n * n + 5 * n + 2; }

int main(void)
{
    for (long long n = 1; n <= 1000000; n++)
        assert(f(n) <= 10 * n * n);                 /* c = 10, n0 = 1 */

    assert(f(5) > 4 * 5 * 5);                       /* n = 5 abhi bhi c = 4 ke liye bahut chhota hai */
    for (long long n = 6; n <= 1000000; n++)
        assert(f(n) <= 4 * n * n);                  /* c = 4, n0 = 6 */

    for (long long n = 1; n <= 1000000; n++)
        assert(f(n) > 3 * n * n);                   /* c = 3 kabhi kaam nahi karta */

    /* ratio f(n)/n^2 3 ke paas pahunchta hai (leading coefficient) */
    for (long long n = 10; n <= 1000000; n *= 10)
        printf("n=%8lld  f(n)/n^2 = %.6f\n", n, (double)f(n) / ((double)n * n));
    printf("p01 OK\n");
    return 0;
}
