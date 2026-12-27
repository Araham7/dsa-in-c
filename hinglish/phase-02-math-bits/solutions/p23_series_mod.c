/* Problem 23: n 10^18 tak ke liye, mod p = 1e9+7 nikaalo:
 *   S1 = 1 + 2 + ... + n          = n(n+1)/2
 *   S2 = 1^2 + 2^2 + ... + n^2    = n(n+1)(2n+1)/6
 *   G  = 1 + 2 + 4 + ... + 2^n    = 2^(n+1) - 1
 * Pehle n ko reduce karo, phir 2 aur 6 ke modular inverses se guna karo.
 */
#include <stdio.h>
#include <assert.h>

#define P 1000000007LL
long long pw(long long a, long long e) { long long r = 1; a %= P; while (e) { if (e & 1) r = r * a % P; a = a * a % P; e >>= 1; } return r; }

long long S1(long long n) { long long x = n % P; return x * ((x + 1) % P) % P * pw(2, P - 2) % P; }
long long S2(long long n)
{
    long long x = n % P;
    return x * ((x + 1) % P) % P * ((2 * x + 1) % P) % P * pw(6, P - 2) % P;
}
long long G(long long n)  { return (pw(2, n + 1) - 1 + P) % P; }

int main(void)
{
    long long s1 = 0, s2 = 0, g = 0;
    for (long long n = 1; n <= 5000; n++) {
        s1 = (s1 + n) % P;
        s2 = (s2 + n * n) % P;
        assert(S1(n) == s1 && S2(n) == s2);
    }
    for (long long n = 0, p2 = 1; n <= 200; n++, p2 = p2 * 2 % P) {
        g = (g + p2) % P;
        assert(G(n) == g);
    }
    printf("S1(10^18)=%lld S2(10^18)=%lld\np23 OK\n", S1(1000000000000000000LL), S2(1000000000000000000LL));
    return 0;
}
