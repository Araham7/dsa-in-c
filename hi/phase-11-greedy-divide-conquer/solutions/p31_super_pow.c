/* प्रश्न 31: a^b mod 1337 जहाँ b बहुत बड़ा है, decimal अंकों के ऐरे की तरह दिया।
 *   a = 2, b = [1,0] -> 2^10 mod 1337 = 1024
 * b के अंकों पर D&C:  अगर b = 10*q + d  तो  a^b = (a^q)^10 * a^d।
 * अंक बाएँ से दाएँ process करें: r = r^10 * a^d (mod m)।  O(len(b) * log 10)।
 * साधारण fast exponentiation से जाँचा जहाँ b 64-bit integer में रखा है
 * (test में b के अधिकतम 17 अंक हैं)।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MODV 1337ULL
static unsigned long long pw(unsigned long long x, unsigned long long e, unsigned long long m) { unsigned long long r = 1 % m; x %= m; while (e) { if (e & 1) r = r * x % m; x = x * x % m; e >>= 1; } return r; }

unsigned long long super_pow(unsigned long long a, const int *digits, int n)
{
    unsigned long long r = 1;
    for (int i = 0; i < n; i++) r = pw(r, 10, MODV) * pw(a, digits[i], MODV) % MODV;
    return r;
}

int main(void)
{
    int b1[] = {3}, b2[] = {1, 0};
    assert(super_pow(2, b1, 1) == 8 && super_pow(2, b2, 2) == 1024);
    int d[18];
    for (int it = 0; it < 20000; it++) {
        unsigned long long a = (unsigned long long)rnd(1, 1 << 30), b = 0;
        int n = rnd(1, 17);
        for (int i = 0; i < n; i++) { d[i] = rnd(0, 9); b = b * 10 + d[i]; }
        assert(super_pow(a, d, n) == pw(a, b, MODV));
    }
    printf("p31 OK\n");
    return 0;
}
