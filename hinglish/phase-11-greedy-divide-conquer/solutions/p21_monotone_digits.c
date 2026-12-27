/* Problem 21: N se chhota ya barabar sabse bada number jiske digits monotone NON-DECREASING hon.
 *   10 -> 9;   1234 -> 1234;   332 -> 299
 * Left se greedy: pehli jagah dhoondho jahan ek digit agle se bada ho;
 * jab tak pichhla digit barabar hai peeche jao (to 332 -> PEHLE 3 par theek karo),
 * us digit ko 1 ghatao, aur uske baad sab 9 kar do.
 * Definition se jaancha: n ko upar chalate hue, aakhri dekha monotone
 * number yaad rakho.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

long long monotone(long long N)
{
    char d[24];
    snprintf(d, sizeof d, "%lld", N);
    int n = (int)strlen(d), i = 0;
    while (i + 1 < n && d[i] <= d[i + 1]) i++;
    if (i + 1 == n) return N;                          /* pehle se monotone */
    while (i > 0 && d[i - 1] == d[i]) i--;             /* barabar digits par peeche jao */
    d[i]--;
    for (int j = i + 1; j < n; j++) d[j] = '9';
    long long r = 0;
    for (int j = 0; j < n; j++) r = r * 10 + (d[j] - '0');
    return r;
}

static int ok(long long x) { char d[24]; snprintf(d, sizeof d, "%lld", x); for (int i = 0; d[i + 1]; i++) if (d[i] > d[i + 1]) return 0; return 1; }

int main(void)
{
    assert(monotone(10) == 9 && monotone(1234) == 1234 && monotone(332) == 299 && monotone(0) == 0);
    long long last_ok = 0;
    for (long long n = 0; n <= 1000000; n++) {
        if (ok(n)) last_ok = n;                        /* n se chhota ya barabar sabse bada monotone number */
        assert(monotone(n) == last_ok);
    }
    for (int it = 0; it < 2000; it++) {               /* bade numbers: property check karo + ki beech mein koi kaam nahi karta */
        long long n = (long long)rnd(0, 1 << 30) * rnd(1, 1 << 20);
        long long m = monotone(n);
        assert(m <= n && ok(m));
        for (long long x = m + 1; x <= n && x <= m + 2000; x++) assert(!ok(x));
    }
    printf("p21 OK\n");
    return 0;
}
