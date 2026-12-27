/* সমস্যা 28: struct হিসেবে জটিল সংখ্যা: যোগ, বিয়োগ, গুণ, মান।
 *             (a+bi)(c+di) = (ac - bd) + (ad + bc)i
 * কম্পাইল নোট: math.h-এর sqrt ব্যবহার করে -> -lm দিয়ে লিংক করো
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

typedef struct { double re, im; } Complex;

Complex c_add(Complex a, Complex b) { return (Complex){a.re + b.re, a.im + b.im}; }
Complex c_sub(Complex a, Complex b) { return (Complex){a.re - b.re, a.im - b.im}; }
Complex c_mul(Complex a, Complex b)
{
    return (Complex){a.re * b.re - a.im * b.im,     /* বাস্তব অংশ      */
                     a.re * b.im + a.im * b.re};    /* কাল্পনিক অংশ */
}
double c_abs(Complex a) { return sqrt(a.re * a.re + a.im * a.im); }

void c_print(const char *label, Complex c)
{
    printf("%s = %.1f %c %.1fi\n", label, c.re, c.im < 0 ? '-' : '+', fabs(c.im));
}

int main(void)
{
    Complex x = {3, 2}, y = {1, -4};
    Complex s = c_add(x, y), d = c_sub(x, y), m = c_mul(x, y);
    c_print("x + y", s);
    c_print("x - y", d);
    c_print("x * y", m);
    assert(s.re == 4 && s.im == -2);
    assert(d.re == 2 && d.im == 6);
    assert(m.re == 11 && m.im == -10);      /* (3+2i)(1-4i) = 3-12i+2i+8 = 11-10i */
    assert(c_abs((Complex){3, 4}) == 5.0);
    printf("p28 OK\n");
    return 0;
}
