/*
 * 04_gcd_lcm.c
 * ------------
 * বিষয় : Euclid-এর অ্যালগরিদমে গরিষ্ঠ সাধারণ গুণনীয়ক, LCM, আর
 *         Extended Euclidean অ্যালগরিদম।
 *
 * Euclid: gcd(a, b) = gcd(b, a % b), আর gcd(a, 0) = a।
 *   gcd(48, 18) -> gcd(18, 12) -> gcd(12, 6) -> gcd(6, 0) = 6
 * কেন কাজ করে: a আর b-এর যেকোনো সাধারণ ভাজক a - q*b = a % b-কেও ভাগ করে।
 * গতি: O(log(min(a, b))) - সংখ্যা প্রতি দুই ধাপে অন্তত অর্ধেক হয়।
 *
 * LCM: lcm(a, b) = a / gcd(a, b) * b      (ওভারফ্লো এড়াতে আগে ভাগ)
 *
 * Extended Euclid: এমন x, y খোঁজে যে  a*x + b*y = gcd(a, b)  (Bezout identity)।
 * পরে মডুলার বিপরীতের জন্য লাগবে।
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
    return a / gcd_iter(a, b) * b;           /* a*b/g ওভারফ্লো করতে পারে; এটা পারে না (ফল ধরলে) */
}

/* g = gcd(a, b) ফেরত দেয় আর x, y এমনভাবে ভরে যে a*x + b*y = g */
long long ext_gcd(long long a, long long b, long long *x, long long *y)
{
    if (b == 0) { *x = 1; *y = 0; return a; }   /* a*1 + 0*0 = a */
    long long x1, y1;
    long long g = ext_gcd(b, a % b, &x1, &y1);
    /* আমরা জানি b*x1 + (a%b)*y1 = g আর a%b = a - (a/b)*b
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

    /* Euclid-এর সবচেয়ে খারাপ ক্ষেত্র: পরপর Fibonacci সংখ্যা */
    steps = 0;
    gcd_rec(1134903170LL, 701408733LL);       /* F45, F44 */
    printf("gcd(F45, F44) took %d calls (log-like, not 10^9)\n", steps);

    long long x, y;
    long long g = ext_gcd(240, 46, &x, &y);
    printf("ext_gcd(240, 46): g=%lld, x=%lld, y=%lld  check: %lld\n", g, x, y, 240 * x + 46 * y);
    assert(240 * x + 46 * y == g && g == 2);
    return 0;
}
