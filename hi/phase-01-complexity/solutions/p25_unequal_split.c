/* प्रश्न 25: T(n) = T(n/3) + T(2n/3) + n, n < 3 के लिए T(n) = 1।
 * रिकर्शन ट्री: हर पूरा स्तर n जोड़ता है; सबसे लंबे रास्ते में
 * log_{3/2} n स्तर हैं  ->  Theta(n log n)।  (मास्टर थ्योरम इसे नहीं सँभाल सकता।)
 * जाँच: T(n) / (n log2 n) लगभग स्थिर रहना चाहिए।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

#define MAXN 3000000
static double memo[MAXN + 1];

double T(int n)
{
    if (n < 3) return 1;
    if (memo[n] != 0) return memo[n];
    return memo[n] = T(n / 3) + T(2 * n / 3) + n;
}

int main(void)
{
    double prev = 0;
    for (int n = 1000; n <= MAXN; n *= 3) {
        double r = T(n) / (n * log2(n));
        printf("n=%8d  T(n)/(n log2 n) = %.4f\n", n, r);
        if (prev) assert(fabs(r - prev) < 0.15);   /* एक स्थिरांक पर टिक जाता है */
        prev = r;
    }
    printf("p25 OK\n");
    return 0;
}
