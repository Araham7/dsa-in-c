/*
 * 04_gcd_lcm.c
 * ------------
 * Topic : Euclid ke algorithm se Greatest Common Divisor, LCM, aur
 *         Extended Euclidean algorithm.
 *
 * Euclid: gcd(a, b) = gcd(b, a % b), aur gcd(a, 0) = a.
 *   gcd(48, 18) -> gcd(18, 12) -> gcd(12, 6) -> gcd(6, 0) = 6
 * Kyun kaam karta hai: a aur b ka koi bhi common divisor a - q*b = a % b ko bhi kaat-ta hai.
 * Speed: O(log(min(a, b))) - numbers har do steps mein kam se kam aadhe hote hain.
 *
 * LCM: lcm(a, b) = a / gcd(a, b) * b      (overflow se bachne ke liye PEHLE bhaag)
 *
 * Extended Euclid: aise x, y dhoondhta hai ki  a*x + b*y = gcd(a, b)  (Bezout identity).
 * Baad mein modular inverses ke liye chahiye.
 */

#include <stdio.h>
#include <assert.h>

static int steps;

long long gcd_rec(long long a, long long b)
{
    steps++;
    return b == 0 ? a : gcd_rec(b, a % b);
}

long long gcd_iter(long long a, long long b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

long long lcm(long long a, long long b)
{
    if (a == 0 || b == 0) return 0;
    return a / gcd_iter(a, b) * b;           /* a*b/g overflow kar sakta hai; ye nahi kar sakta (agar result fit ho) */
}

/* g = gcd(a, b) return karta hai aur x, y aise bharta hai ki a*x + b*y = g */
long long ext_gcd(long long a, long long b, long long *x, long long *y)
{
    if (b == 0) { *x = 1; *y = 0; return a; }   /* a*1 + 0*0 = a */
    long long x1, y1;
    long long g = ext_gcd(b, a % b, &x1, &y1);
    /* Hum jaante hain b*x1 + (a%b)*y1 = g aur a%b = a - (a/b)*b
       => a*y1 + b*(x1 - (a/b)*y1) = g                                  */
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

int main(void)
{
    steps = 0;
    printf("gcd(48, 18) = %lld in %d calls\n", gcd_rec(48, 18), steps);
    printf("gcd_iter(-24, 36) = %lld\n", gcd_iter(-24, 36));
    printf("lcm(4, 6) = %lld, lcm(21, 6) = %lld\n", lcm(4, 6), lcm(21, 6));

    /* Euclid ka worst case: lagatar Fibonacci numbers */
    steps = 0;
    gcd_rec(1134903170LL, 701408733LL);       /* F45, F44 */
    printf("gcd(F45, F44) took %d calls (log-like, not 10^9)\n", steps);

    long long x, y;
    long long g = ext_gcd(240, 46, &x, &y);
    printf("ext_gcd(240, 46): g=%lld, x=%lld, y=%lld  check: %lld\n", g, x, y, 240 * x + 46 * y);
    assert(240 * x + 46 * y == g && g == 2);
    return 0;
}
