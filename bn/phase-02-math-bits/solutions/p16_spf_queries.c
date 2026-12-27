/* সমস্যা 16: x <= 10^6-এ Q-টি প্রশ্ন "x-এর ভিন্ন মৌলিক উৎপাদকের সংখ্যা" আর
 *             "x-এর ভাজকের সংখ্যা"-র উত্তর দ্রুত দাও।
 * Smallest-prime-factor sieve একবার বানাও (O(N log log N)); প্রতিটি প্রশ্ন
 * spf[x] দিয়ে ভাগ করে x-কে O(log x)-এ উৎপাদকে ভাঙে।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define N 1000000
static int spf[N + 1];

void build(void)
{
    for (int i = 0; i <= N; i++) spf[i] = i;
    for (long long p = 2; p * p <= N; p++)
        if (spf[p] == p)
            for (long long m = p * p; m <= N; m += p)
                if (spf[m] == m) spf[m] = (int)p;
}

void query(int x, int *distinct, int *divisors)
{
    *distinct = 0;
    *divisors = 1;
    while (x > 1) {
        int p = spf[x], e = 0;
        while (x % p == 0) { x /= p; e++; }
        (*distinct)++;
        *divisors *= (e + 1);
    }
}

int main(void)
{
    build();
    int d, c;
    query(360, &d, &c);    assert(d == 3 && c == 24);
    query(1, &d, &c);      assert(d == 0 && c == 1);
    query(999983, &d, &c); assert(d == 1 && c == 2);
    query(720720, &d, &c); assert(d == 6 && c == 240);

    long long total = 0;
    for (int x = 1; x <= N; x++) { query(x, &d, &c); total += c; }
    printf("sum of d(x) for x <= 10^6 = %lld\n", total);
    assert(total == 13970034);
    printf("p16 OK\n");
    return 0;
}
