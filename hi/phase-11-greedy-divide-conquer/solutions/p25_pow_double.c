/* प्रश्न 25: double x और int n के लिए pow(x, n) implement करें (n ऋणात्मक हो सकता है,
 *             INT_MIN भी) O(log n) में।
 * जाल:
 *   - n = INT_MIN: -n int को overflow करता है! पहले long long में बदलें।
 *   - ऋणात्मक n: x^|n| निकालें फिर 1/result लें।
 * C library pow() से relative tolerance के साथ जाँचा गया।
 */
#include <stdio.h>
#include <math.h>
#include <limits.h>
#include <assert.h>
#include "rnd.h"

double my_pow(double x, int n)
{
    long long e = n;                                   /* INT_MIN के लिए भी सुरक्षित */
    int neg = e < 0;
    if (neg) e = -e;
    double r = 1.0;
    while (e) { if (e & 1) r *= x; x *= x; e >>= 1; }
    return neg ? 1.0 / r : r;
}

int main(void)
{
    assert(fabs(my_pow(2.0, 10) - 1024.0) < 1e-9 && fabs(my_pow(2.0, -2) - 0.25) < 1e-12);
    assert(my_pow(1.0, INT_MIN) == 1.0 && my_pow(-1.0, INT_MIN) == 1.0 && my_pow(2.0, INT_MIN) == 0.0);
    for (int it = 0; it < 100000; it++) {
        double x = rnd(-2000, 2000) / 1000.0;
        int n = rnd(-60, 60);
        if (x == 0 && n < 0) continue;
        double a = my_pow(x, n), b = pow(x, n);
        assert(fabs(a - b) <= 1e-9 * fabs(b) + 1e-300);
    }
    printf("p25 OK\n");
    return 0;
}
