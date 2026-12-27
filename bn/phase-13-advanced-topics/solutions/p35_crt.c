/* সমস্যা 35: CHINESE REMAINDER THEOREM, সাধারণ সংস্করণ (moduli coprime হওয়া জরুরি নয়)।
 *   x = r1 (mod m1), x = r2 (mod m2), ...   ->  x = R (mod L) বা "কোনো solution নেই"।
 * একবারে দুটি congruence merge করো: x = r1 + m1*t, লাগবে m1*t = r2 - r1 (mod m2)।
 * g = gcd(m1, m2) হলে: সমাধানযোগ্য যদি g (r2 - r1)-কে ভাগ করে; তারপর
 * t = ((r2 - r1)/g) * inv(m1/g mod m2/g)  (mod m2/g), and L = lcm(m1, m2).
 * inv আসে extended Euclid অ্যালগরিদম থেকে।
 * [0, lcm)-এ brute force x দিয়ে যাচাই।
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

/* solution থাকলে 1 ফেরত দেয় আর *R, *L set করে */
int crt(const ll *r, const ll *m, int k, ll *R, ll *L)
{
    ll r0 = mod(r[0], m[0]), m0 = m[0];
    for (int i = 1; i < k; i++) {
        ll x, y, g = ext_gcd(m0, m[i], &x, &y), diff = r[i] - r0;
        if (diff % g) return 0;
        ll mg = m[i] / g;
        ll t = mod((diff / g) % mg * mod(x, mg), mg);  /* x = mg modulo m0/g-এর inverse */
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
    ll r2[] = {1, 2}, m2[] = {4, 6};                   /* x বিজোড় আর x জোড়: অসম্ভব */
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
