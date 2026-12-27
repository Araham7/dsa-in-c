/* সমস্যা 26: T(n) = 2T(sqrt n) + log2 n,  n <= 2-এ T(n) = 1।
 * m = log2 n বসাও (তাহলে sqrt n = 2^(m/2)) আর S(m) = T(2^m):
 *     S(m) = 2S(m/2) + m   ->   S(m) = Theta(m log m)
 * তাই  T(n) = Theta(log n * log log n)।
 * n = 2^m, m = 2^j দিয়ে সংখ্যায় যাচাই করো (যাতে বর্গমূল সঠিক থাকে)।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

/* T সরাসরি m = log2 n দিয়ে প্রকাশ, বিশাল সংখ্যা এড়াতে */
double S(double m) { return m <= 1 ? 1 : 2 * S(m / 2) + m; }

int main(void)
{
    for (int j = 2; j <= 30; j += 4) {
        double m = pow(2, j);                 /* n = 2^m, একটি বিশাল n */
        double r = S(m) / (m * log2(m));
        printf("log2 n = 2^%2d   T(n)/(log n * log log n) = %.4f\n", j, r);
        assert(r > 0.9 && r < 1.6);
    }
    printf("p26 OK\n");
    return 0;
}
