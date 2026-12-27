/* সমস্যা 09: পূর্ণসংখ্যায় a*x + b*y = c সমাধান করো (a, b দুটোই 0 নয়)।
 *   তখনই সমাধানযোগ্য যখন g = gcd(a, b) c-কে ভাগ করে।
 *   Extended Euclid দেয় a*x0 + b*y0 = g। c/g দিয়ে গুণ করো:
 *       x = x0 * c/g,  y = y0 * c/g
 *   সব সমাধান: x + k*(b/g),  y - k*(a/g)  যেকোনো পূর্ণসংখ্যা k-এ।
 * উদাহরণ: 3x + 6y = 9  -> g = 3, একটি সমাধান x=3, y=0 (আরও আছে)।
 *          4x + 6y = 5  -> 2 5-কে ভাগ করে না -> কোনো সমাধান নেই।
 */
#include <stdio.h>
#include <assert.h>

long long ext_gcd(long long a, long long b, long long *x, long long *y)
{
    if (b == 0) { *x = (a >= 0) ? 1 : -1; *y = 0; return a >= 0 ? a : -a; }
    long long x1, y1, g = ext_gcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

int solve(long long a, long long b, long long c, long long *x, long long *y)
{
    long long x0, y0, g = ext_gcd(a, b, &x0, &y0);
    if (g == 0 || c % g != 0) return 0;
    *x = x0 * (c / g);
    *y = y0 * (c / g);
    return 1;
}

int main(void)
{
    long long x, y;
    assert(solve(3, 6, 9, &x, &y) && 3 * x + 6 * y == 9);
    assert(!solve(4, 6, 5, &x, &y));
    assert(solve(240, 46, 2, &x, &y) && 240 * x + 46 * y == 2);
    assert(solve(-5, 3, 7, &x, &y) && -5 * x + 3 * y == 7);

    /* একটি থেকে আরও সমাধান বানাও */
    solve(7, 11, 1, &x, &y);
    for (int k = -3; k <= 3; k++)
        assert(7 * (x + k * 11) + 11 * (y - k * 7) == 1);
    printf("7x + 11y = 1: x=%lld y=%lld (+k*11, -k*7)\np09 OK\n", x, y);
    return 0;
}
