/* সমস্যা 03: double x আর যেকোনো পূর্ণসংখ্যা n (ঋণাত্মক আর
 *             খুব বড় |n| সহ)-এর জন্য O(log n) recursive call-এ power(x, n)।
 *   n < 0   -> 1 / power(x, -n)   (সাবধান: LLONG_MIN-এ -n overflow করে, তাই
 *              ঋণাত্মক n-কে n / 2-এ recurse করে সামলাই, যা চিহ্ন রাখে)
 *   half = power(x, n / 2); result = half * half * (n বিজোড় হলে বাড়তি উৎপাদক)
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
    double half = power(x, n / 2);           /* n / 2 0-এর দিকে কাটে, চিহ্ন থাকে */
    double r = half * half;
    if (n % 2 == 1)  r *= x;                 /* ধনাত্মক বিজোড় */
    if (n % 2 == -1) r /= x;                 /* ঋণাত্মক বিজোড় */
    return r;
}

int main(void)
{
    assert(power(2, 10) == 1024.0);
    assert(power(2, -2) == 0.25);
    assert(fabs(power(2.1, 3) - 9.261) < 1e-9);
    assert(power(1.0, LLONG_MIN) == 1.0);   /* overflow-এর ঝামেলা নেই */
    calls = 0;
    power(1.0000001, 1000000000000LL);
    printf("calls for n = 10^12: %d\n", calls);
    assert(calls <= 42);
    for (int n = -30; n <= 30; n++) assert(fabs(power(1.5, n) - pow(1.5, n)) < 1e-9 * pow(1.5, n > 0 ? n : -n));
    printf("p03 OK\n");
    return 0;
}
