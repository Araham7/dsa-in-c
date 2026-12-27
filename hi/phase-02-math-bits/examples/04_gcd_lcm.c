/*
 * 04_gcd_lcm.c
 * ------------
 * विषय : Euclid के एल्गोरिदम से महत्तम समापवर्तक, LCM, और
 *         Extended Euclidean एल्गोरिदम।
 *
 * Euclid: gcd(a, b) = gcd(b, a % b), और gcd(a, 0) = a।
 *   gcd(48, 18) -> gcd(18, 12) -> gcd(12, 6) -> gcd(6, 0) = 6
 * क्यों काम करता है: a और b का कोई भी उभयनिष्ठ भाजक a - q*b = a % b को भी विभाजित करता है।
 * गति: O(log(min(a, b))) - संख्याएँ हर दो चरणों में कम से कम आधी होती हैं।
 *
 * LCM: lcm(a, b) = a / gcd(a, b) * b      (ओवरफ़्लो से बचने के लिए पहले भाग)
 *
 * Extended Euclid: ऐसे x, y खोजता है कि  a*x + b*y = gcd(a, b)  (Bezout identity)।
 * बाद में मॉड्यूलर व्युत्क्रम के लिए चाहिए।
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
    return a / gcd_iter(a, b) * b;           /* a*b/g ओवरफ़्लो कर सकता है; यह नहीं कर सकता (अगर परिणाम समाए) */
}

/* g = gcd(a, b) लौटाता है और x, y ऐसे भरता है कि a*x + b*y = g */
long long ext_gcd(long long a, long long b, long long *x, long long *y)
{
    if (b == 0) { *x = 1; *y = 0; return a; }   /* a*1 + 0*0 = a */
    long long x1, y1;
    long long g = ext_gcd(b, a % b, &x1, &y1);
    /* हम जानते हैं b*x1 + (a%b)*y1 = g और a%b = a - (a/b)*b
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

    /* Euclid की सबसे बुरी स्थिति: लगातार Fibonacci संख्याएँ */
    steps = 0;
    gcd_rec(1134903170LL, 701408733LL);       /* F45, F44 */
    printf("gcd(F45, F44) took %d calls (log-like, not 10^9)\n", steps);

    long long x, y;
    long long g = ext_gcd(240, 46, &x, &y);
    printf("ext_gcd(240, 46): g=%lld, x=%lld, y=%lld  check: %lld\n", g, x, y, 240 * x + 46 * y);
    assert(240 * x + 46 * y == g && g == 2);
    return 0;
}
