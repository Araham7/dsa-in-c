/* प्रश्न 34: क्या 64-bit संख्या prime है? Deterministic MILLER-RABIN।
 * n - 1 = d * 2^s लिखें जहाँ d विषम है। Base a के लिए, n pass होता है अगर a^d = 1 या
 * किसी r < s के लिए a^(d*2^r) = -1 (mod n)। पहले 12 primes bases की तरह, test
 * हर n < 3.3 * 10^24 के लिए साबित सही है, इसलिए सभी 64-bit संख्याओं के लिए।
 * mulmod unsigned __int128 इस्तेमाल करता है ताकि a*b कभी overflow न हो।
 * जाँचा: सभी n < 200000 sieve के विरुद्ध; random n < 10^12 trial division के विरुद्ध;
 * मशहूर cases (Carmichael numbers, 2^61-1, सबसे बड़ा 64-bit prime)।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "rnd.h"

typedef unsigned long long u64;
static u64 mulmod(u64 a, u64 b, u64 m) { return (u64)((unsigned __int128)a * b % m); }
static u64 powmod(u64 a, u64 e, u64 m) { u64 r = 1; a %= m; while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; } return r; }

int is_prime(u64 n)
{
    static const u64 bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; i++) { if (n == bases[i]) return 1; if (n % bases[i] == 0) return 0; }
    u64 d = n - 1; int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        u64 x = powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        int ok = 0;
        for (int r = 1; r < s && !ok; r++) { x = mulmod(x, x, n); ok = x == n - 1; }
        if (!ok) return 0;                             /* एक witness: n पक्का composite है */
    }
    return 1;
}

static int trial(u64 n) { if (n < 2) return 0; for (u64 d = 2; d * d <= n; d++) if (n % d == 0) return 0; return 1; }

int main(void)
{
    static char comp[200000];
    for (int i = 2; i < 200000; i++) if (!comp[i]) for (long long j = (long long)i * i; j < 200000; j += i) comp[j] = 1;
    for (int i = 0; i < 200000; i++) assert(is_prime(i) == (i >= 2 && !comp[i]));
    for (int it = 0; it < 3000; it++) {
        u64 n = (u64)rnd(0, 1000000) * 1000000ULL + (u64)rnd(0, 999999);
        assert(is_prime(n) == trial(n));
    }
    u64 carm[] = {561, 1105, 1729, 2465, 2821, 6601, 8911, 3215031751ULL};
    for (int i = 0; i < 8; i++) assert(!is_prime(carm[i]));
    assert(is_prime((1ULL << 61) - 1) && is_prime(18446744073709551557ULL) && !is_prime(18446744073709551615ULL));
    assert(!is_prime(1000000007ULL * 998244353ULL));
    printf("p34 OK\n");
    return 0;
}
