/* प्रश्न 35: CHINESE REMAINDER THEOREM, general संस्करण (moduli का coprime होना ज़रूरी नहीं)।
 *   x = r1 (mod m1), x = r2 (mod m2), ...   ->  x = R (mod L) या "कोई solution नहीं"।
 * एक बार में दो congruences merge करें: x = r1 + m1*t, चाहिए m1*t = r2 - r1 (mod m2)।
 * g = gcd(m1, m2) के साथ: हल हो सकता है अगर g (r2 - r1) को divide करे; फिर
 * t = ((r2 - r1)/g) * inv(m1/g mod m2/g)  (mod m2/g), and L = lcm(m1, m2).
 * inv extended Euclid एल्गोरिदम से आता है।
 * [0, lcm) में brute force x से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

typedef long long ll;
static ll ext_gcd(ll a, ll b, ll *x, ll *y)            /* a x + b y = g */
{
    if (!b) { *x = 1; *y = 0; return a; }
    ll x1, y1, g = ext_gcd(b, a % b, &x1, &y1);
    *x = y1; *y = x1 - (a / b) * y1;
    return g;
}
static ll mod(ll a, ll m) { a %= m; return a < 0 ? a + m : a; }

/* solution हो तो 1 लौटाता है और *R, *L set करता है */
int crt(const ll *r, const ll *m, int k, ll *R, ll *L)
{
    ll r0 = mod(r[0], m[0]), m0 = m[0];
    for (int i = 1; i < k; i++) {
        ll x, y, g = ext_gcd(m0, m[i], &x, &y), diff = r[i] - r0;
        if (diff % g) return 0;
        ll mg = m[i] / g;
        ll t = mod((diff / g) % mg * mod(x, mg), mg);  /* x = mg modulo m0/g का inverse */
        r0 = r0 + m0 * t;
        m0 = m0 / g * m[i];
        r0 = mod(r0, m0);
    }
    *R = r0; *L = m0;
    return 1;
}

int main(void)
{
    ll r[4], m[4], R, L;
    ll r1[] = {2, 3, 2}, m1[] = {3, 5, 7};
    assert(crt(r1, m1, 3, &R, &L) && R == 23 && L == 105);
    ll r2[] = {1, 2}, m2[] = {4, 6};                   /* x विषम और x सम: असंभव */
    assert(!crt(r2, m2, 2, &R, &L));
    int sols = 0;
    for (int it = 0; it < 20000; it++) {
        int k = rnd(1, 3);
        ll lcm = 1;
        for (int i = 0; i < k; i++) {
            m[i] = rnd(1, 30); r[i] = rnd(-50, 50);
            ll x, y, g = ext_gcd(lcm, m[i], &x, &y);
            lcm = lcm / g * m[i];
        }
        ll want = -1;
        for (ll x = 0; x < lcm && want < 0; x++) { int ok = 1; for (int i = 0; i < k && ok; i++) ok = mod(x - r[i], m[i]) == 0; if (ok) want = x; }
        int got = crt(r, m, k, &R, &L);
        assert(got == (want >= 0));
        if (got) { assert(R == want && L == lcm); sols++; }
    }
    assert(sols > 1000);
    printf("p35 OK\n");
    return 0;
}
