/* प्रश्न 03: double x और किसी भी पूर्णांक n (ऋणात्मक और
 *             बहुत बड़े |n| समेत) के लिए O(log n) recursive calls में power(x, n)।
 *   n < 0   -> 1 / power(x, -n)   (ध्यान: LLONG_MIN के लिए -n overflow होता है, इसलिए
 *              हम ऋणात्मक n को n / 2 पर recurse करके सँभालते हैं जो चिह्न रखता है)
 *   half = power(x, n / 2); result = half * half * (n विषम हो तो अतिरिक्त गुणनखंड)
 */
#include <stdio.h>
#include <math.h>
#include <limits.h>
#include <assert.h>

static int calls;

double power(double x, long long n)
{
    calls++;
    if (n == 0) return 1.0;
    double half = power(x, n / 2);           /* n / 2 0 की ओर काटता है, चिह्न रहता है */
    double r = half * half;
    if (n % 2 == 1)  r *= x;                 /* धनात्मक विषम */
    if (n % 2 == -1) r /= x;                 /* ऋणात्मक विषम */
    return r;
}

int main(void)
{
    assert(power(2, 10) == 1024.0);
    assert(power(2, -2) == 0.25);
    assert(fabs(power(2.1, 3) - 9.261) < 1e-9);
    assert(power(1.0, LLONG_MIN) == 1.0);   /* overflow की कोई परेशानी नहीं */
    calls = 0;
    power(1.0000001, 1000000000000LL);
    printf("calls for n = 10^12: %d\n", calls);
    assert(calls <= 42);
    for (int n = -30; n <= 30; n++) assert(fabs(power(1.5, n) - pow(1.5, n)) < 1e-9 * pow(1.5, n > 0 ? n : -n));
    printf("p03 OK\n");
    return 0;
}
