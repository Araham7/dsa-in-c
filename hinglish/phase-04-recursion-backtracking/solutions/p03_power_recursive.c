/* Problem 03: double x aur KISI BHI integer n (negative aur
 *             bahut bade |n| samet) ke liye O(log n) recursive calls mein power(x, n).
 *   n < 0   -> 1 / power(x, -n)   (dhyaan: LLONG_MIN ke liye -n overflow hota hai, isliye
 *              hum negative n ko n / 2 par recurse karke sambhalte hain jo sign rakhta hai)
 *   half = power(x, n / 2); result = half * half * (n odd ho to extra factor)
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
    double half = power(x, n / 2);           /* n / 2 0 ki taraf truncate karta hai, sign rehta hai */
    double r = half * half;
    if (n % 2 == 1)  r *= x;                 /* positive odd */
    if (n % 2 == -1) r /= x;                 /* negative odd */
    return r;
}

int main(void)
{
    assert(power(2, 10) == 1024.0);
    assert(power(2, -2) == 0.25);
    assert(fabs(power(2.1, 3) - 9.261) < 1e-9);
    assert(power(1.0, LLONG_MIN) == 1.0);   /* overflow ki koi pareshani nahi */
    calls = 0;
    power(1.0000001, 1000000000000LL);
    printf("calls for n = 10^12: %d\n", calls);
    assert(calls <= 42);
    for (int n = -30; n <= 30; n++) assert(fabs(power(1.5, n) - pow(1.5, n)) < 1e-9 * pow(1.5, n > 0 ? n : -n));
    printf("p03 OK\n");
    return 0;
}
