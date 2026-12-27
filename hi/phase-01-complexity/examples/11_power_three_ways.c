/*
 * 11_power_three_ways.c
 * ---------------------
 * विषय : x^n (mod m) निकालने के लिए O(n) बनाम O(log n), गुणा गिनकर।
 *
 * तेज़ घातांक का विचार:
 *   x^n = (x^(n/2))^2           अगर n सम
 *   x^n = x * (x^(n/2))^2       अगर n विषम
 * घातांक हर चरण में आधा होता है -> लगभग log2(n) चरण।
 * फ़ेज़ 2 इसका बहुत उपयोग करता है (मॉड्यूलर अंकगणित)।
 */

#include <stdio.h>
#include <assert.h>

static long long mults;
#define MOD 1000000007LL

long long power_slow(long long x, long long n)          /* O(n) */
{
    long long r = 1;
    for (long long i = 0; i < n; i++) {
        r = r * x % MOD;
        mults++;
    }
    return r;
}

long long power_fast_rec(long long x, long long n)      /* O(log n), recursive */
{
    if (n == 0) return 1;
    long long half = power_fast_rec(x, n / 2);          /* एक रिकर्सिव कॉल */
    mults++;
    long long r = half * half % MOD;
    if (n % 2 == 1) { r = r * x % MOD; mults++; }
    return r;
}

long long power_fast_iter(long long x, long long n)     /* O(log n), iterative */
{
    long long r = 1;
    x %= MOD;
    while (n > 0) {
        if (n & 1) { r = r * x % MOD; mults++; }        /* सबसे निचला बिट सेट है? */
        x = x * x % MOD;
        mults++;
        n >>= 1;                                        /* सबसे निचला बिट हटाएँ */
    }
    return r;
}

int main(void)
{
    long long ns[] = {10, 1000, 1000000, 100000000};
    printf("%12s %14s %14s %14s\n", "n", "slow mults", "fast(rec)", "fast(iter)");
    for (int k = 0; k < 4; k++) {
        long long n = ns[k], a, b, c, s, f1, f2;
        mults = 0; a = power_slow(3, n);      s = mults;
        mults = 0; b = power_fast_rec(3, n);  f1 = mults;
        mults = 0; c = power_fast_iter(3, n); f2 = mults;
        assert(a == b && b == c);
        printf("%12lld %14lld %14lld %14lld\n", n, s, f1, f2);
    }
    /* चेतावनी: power(x, n/2) * power(x, n/2) (दो कॉल) लिखने से यह
       T(n) = 2T(n/2) + 1 = फिर से O(n) हो जाता है! आधा हमेशा वेरिएबल में रखें। */
    return 0;
}
