/* प्रश्न 21: N से छोटी या बराबर सबसे बड़ी संख्या जिसके अंक monotone NON-DECREASING हों।
 *   10 -> 9;   1234 -> 1234;   332 -> 299
 * बाएँ से greedy: पहली जगह खोजें जहाँ एक अंक अगले से बड़ा हो;
 * जब तक पिछला अंक बराबर है पीछे जाएँ (तो 332 -> पहले 3 पर ठीक करें),
 * उस अंक को 1 घटाएँ, और उसके बाद सब 9 कर दें।
 * Definition से जाँचा: n को ऊपर चलाते हुए, आख़िरी देखी monotone
 * संख्या याद रखें।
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
    if (i + 1 == n) return N;                          /* पहले से monotone */
    while (i > 0 && d[i - 1] == d[i]) i--;             /* बराबर अंकों पर पीछे जाएँ */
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
        if (ok(n)) last_ok = n;                        /* n से छोटी या बराबर सबसे बड़ी monotone संख्या */
        assert(monotone(n) == last_ok);
    }
    for (int it = 0; it < 2000; it++) {               /* बड़ी संख्याएँ: property जाँचें + कि बीच में कोई काम नहीं करती */
        long long n = (long long)rnd(0, 1 << 30) * rnd(1, 1 << 20);
        long long m = monotone(n);
        assert(m <= n && ok(m));
        for (long long x = m + 1; x <= n && x <= m + 2000; x++) assert(!ok(x));
    }
    printf("p21 OK\n");
    return 0;
}
