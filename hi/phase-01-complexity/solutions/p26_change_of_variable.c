/* प्रश्न 26: T(n) = 2T(sqrt n) + log2 n,  n <= 2 के लिए T(n) = 1।
 * m = log2 n रखें (तो sqrt n = 2^(m/2)) और S(m) = T(2^m):
 *     S(m) = 2S(m/2) + m   ->   S(m) = Theta(m log m)
 * इसलिए  T(n) = Theta(log n * log log n)।
 * n = 2^m, m = 2^j के साथ संख्यात्मक रूप से जाँचें (ताकि वर्गमूल सटीक रहें)।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

/* T को सीधे m = log2 n के ज़रिए लिखा, बहुत बड़ी संख्याओं से बचने के लिए */
double S(double m) { return m <= 1 ? 1 : 2 * S(m / 2) + m; }

int main(void)
{
    for (int j = 2; j <= 30; j += 4) {
        double m = pow(2, j);                 /* n = 2^m, एक बेहद बड़ा n */
        double r = S(m) / (m * log2(m));
        printf("log2 n = 2^%2d   T(n)/(log n * log log n) = %.4f\n", j, r);
        assert(r > 0.9 && r < 1.6);
    }
    printf("p26 OK\n");
    return 0;
}
