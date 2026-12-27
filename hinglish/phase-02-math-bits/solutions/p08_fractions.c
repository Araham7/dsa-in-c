/* Problem 08: Fractions. a/b + c/d ko jodo, guna karo aur saral karo.
 *   saral: numerator aur denominator ko unke gcd se bhaag do, sign numerator mein rakho
 *   jod: (a*d + c*b) / (b*d), par common denominator ke roop mein lcm(b, d) use karo taaki
 *        numbers chhote rahein.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct { long long num, den; } Frac;

long long gcd(long long a, long long b) { a = llabs(a); b = llabs(b); while (b) { long long t = a % b; a = b; b = t; } return a; }

Frac simplify(Frac f)
{
    if (f.den < 0) { f.num = -f.num; f.den = -f.den; }   /* sign num mein rehta hai */
    long long g = gcd(f.num, f.den);
    if (g) { f.num /= g; f.den /= g; }
    if (f.num == 0) f.den = 1;
    return f;
}

Frac add(Frac x, Frac y)
{
    long long l = x.den / gcd(x.den, y.den) * y.den;      /* denominators ka lcm */
    Frac r = { x.num * (l / x.den) + y.num * (l / y.den), l };
    return simplify(r);
}

Frac mul(Frac x, Frac y)
{
    /* overflow se bachne ke liye pehle cross-cancel */
    long long g1 = gcd(x.num, y.den), g2 = gcd(y.num, x.den);
    if (!g1) g1 = 1;
    if (!g2) g2 = 1;
    Frac r = { (x.num / g1) * (y.num / g2), (x.den / g2) * (y.den / g1) };
    return simplify(r);
}

int main(void)
{
    Frac s = add((Frac){1, 6}, (Frac){1, 3});
    assert(s.num == 1 && s.den == 2);                     /* 1/6 + 1/3 = 1/2 */
    Frac m = mul((Frac){2, 3}, (Frac){9, 4});
    assert(m.num == 3 && m.den == 2);                     /* 18/12 = 3/2 */
    Frac n = simplify((Frac){6, -8});
    assert(n.num == -3 && n.den == 4);

    /* 1/1 + 1/2 + ... + 1/10 = 7381/2520 */
    Frac h = {0, 1};
    for (int i = 1; i <= 10; i++) h = add(h, (Frac){1, i});
    printf("H(10) = %lld/%lld\n", h.num, h.den);
    assert(h.num == 7381 && h.den == 2520);
    printf("p08 OK\n");
    return 0;
}
