/*
 * 07_divisors.c
 * -------------
 * विषय : O(sqrt n) में भाजक सूचीबद्ध करना, और अभाज्य गुणनखंड से
 *         भाजक-गिनती / भाजक-योग सूत्र।
 *
 * भाजक जोड़ियों (d, n/d) में आते हैं:  36 -> (1,36) (2,18) (3,12) (4,9) (6,6)
 * इसलिए हम d को सिर्फ़ sqrt(n) तक लूप करते हैं और d और n/d दोनों दर्ज करते हैं
 * (ध्यान दें: जब d == n/d तो एक ही बार दर्ज करें)।
 *
 * अगर n = p1^e1 * p2^e2 * ... तो
 *   भाजकों की संख्या  d(n) = (e1 + 1)(e2 + 1)...
 *   भाजकों का योग      s(n) = prod (p^(e+1) - 1) / (p - 1)
 *   360 = 2^3 3^2 5  -> d = 4*3*2 = 24
 */

#include <stdio.h>
#include <assert.h>

int list_divisors(long long n, long long *out)
{
    int small = 0, large = 0;
    long long big[200];                 /* n/d वाले आधे, उलटे क्रम में जमा किए */
    for (long long d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            out[small++] = d;
            if (d != n / d) big[large++] = n / d;
        }
    }
    for (int i = large - 1; i >= 0; i--) out[small++] = big[i];   /* क्रमबद्ध क्रम रखें */
    return small;
}

int count_divisors(long long n)          /* सूत्र के ज़रिए */
{
    int total = 1;
    for (long long p = 2; p * p <= n; p++) {
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        total *= (e + 1);
    }
    if (n > 1) total *= 2;               /* घातांक 1 वाला बचा अभाज्य */
    return total;
}

long long sum_divisors(long long n)
{
    long long total = 1;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p) continue;
        long long term = 1, pk = 1;      /* 1 + p + p^2 + ... + p^e */
        while (n % p == 0) { n /= p; pk *= p; term += pk; }
        total *= term;
    }
    if (n > 1) total *= (1 + n);
    return total;
}

int main(void)
{
    long long d[400];
    int k = list_divisors(36, d);
    printf("divisors of 36: ");
    for (int i = 0; i < k; i++) printf("%lld ", d[i]);
    printf("(count %d)\n", k);

    printf("d(360) = %d, s(360) = %lld\n", count_divisors(360), sum_divisors(360));
    assert(count_divisors(360) == 24);
    assert(sum_divisors(360) == 1170);
    assert(list_divisors(360, d) == 24);

    long long sum = 0;
    k = list_divisors(1000000, d);
    for (int i = 0; i < k; i++) sum += d[i];
    assert(sum == sum_divisors(1000000));
    printf("10^6 has %d divisors summing to %lld\n", k, sum);
    return 0;
}
