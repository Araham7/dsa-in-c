/* Problem 26: T(n) = 2T(sqrt n) + log2 n,  T(n) = 1 for n <= 2.
 * Substitute m = log2 n (so sqrt n = 2^(m/2)) and S(m) = T(2^m):
 *     S(m) = 2S(m/2) + m   ->   S(m) = Theta(m log m)
 * so  T(n) = Theta(log n * log log n).
 * Check numerically with n = 2^m for m = 2^j (so square roots stay exact).
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

/* T expressed through m = log2 n directly, to avoid huge numbers */
double S(double m) { return m <= 1 ? 1 : 2 * S(m / 2) + m; }

int main(void)
{
    for (int j = 2; j <= 30; j += 4) {
        double m = pow(2, j);                 /* n = 2^m, an astronomically large n */
        double r = S(m) / (m * log2(m));
        printf("log2 n = 2^%2d   T(n)/(log n * log log n) = %.4f\n", j, r);
        assert(r > 0.9 && r < 1.6);
    }
    printf("p26 OK\n");
    return 0;
}
