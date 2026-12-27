/* সমস্যা 21: N-এর সমান বা ছোট বৃহত্তম সংখ্যা যার অঙ্ক monotone NON-DECREASING।
 *   10 -> 9;   1234 -> 1234;   332 -> 299
 * বাঁ থেকে greedy: প্রথম স্থান খোঁজো যেখানে একটি অঙ্ক পরেরটির চেয়ে বড়;
 * আগের অঙ্ক সমান হলে পিছিয়ে যাও (তাই 332 -> প্রথম 3-এ ঠিক করো),
 * সেই অঙ্ক 1 কমাও, আর পরের সব 9 করো।
 * সংজ্ঞা দিয়ে যাচাই: n ওপরে চালিয়ে শেষ দেখা monotone
 * সংখ্যা মনে রাখো।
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
    if (i + 1 == n) return N;                          /* আগেই monotone */
    while (i > 0 && d[i - 1] == d[i]) i--;             /* সমান অঙ্কে পিছিয়ে যাও */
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
        if (ok(n)) last_ok = n;                        /* n-এর সমান বা ছোট বৃহত্তম monotone সংখ্যা */
        assert(monotone(n) == last_ok);
    }
    for (int it = 0; it < 2000; it++) {               /* বড় সংখ্যা: গুণ যাচাই করো + মাঝে কেউ কাজ করে না */
        long long n = (long long)rnd(0, 1 << 30) * rnd(1, 1 << 20);
        long long m = monotone(n);
        assert(m <= n && ok(m));
        for (long long x = m + 1; x <= n && x <= m + 2000; x++) assert(!ok(x));
    }
    printf("p21 OK\n");
    return 0;
}
