/* प्रश्न 17: n! के पीछे कितने शून्य हैं?
 *   पीछे का शून्य = एक गुणनखंड 10 = 2 * 5। 2 के गुणनखंड बहुत हैं, इसलिए 5 गिनें:
 *   शून्य = n/5 + n/25 + n/125 + ...   (p = 5 के लिए Legendre का सूत्र)
 *   100! -> 20 + 4 = 24 शून्य।  O(log n)
 * सामान्यीकरण: n! में अभाज्य p का घातांक = sum n / p^k।
 */
#include <stdio.h>
#include <assert.h>

long long trailing_zeros(long long n)
{
    long long z = 0;
    for (long long p = 5; p <= n; p *= 5) z += n / p;
    return z;
}

long long legendre(long long n, long long p)
{
    long long e = 0;
    while (n) { n /= p; e += n; }
    return e;
}

int main(void)
{
    assert(trailing_zeros(4) == 0);
    assert(trailing_zeros(5) == 1);
    assert(trailing_zeros(25) == 6);
    assert(trailing_zeros(100) == 24);
    assert(trailing_zeros(1000000000LL) == 249999998LL);

    /* छोटे मामलों को double से n! निकालकर जाँचें? सटीक जाँच इस्तेमाल करें:
       गुणनखंड 5 सीधे गिनें */
    for (long long n = 1; n <= 500; n++) {
        long long fives = 0;
        for (long long k = 1; k <= n; k++) for (long long t = k; t % 5 == 0; t /= 5) fives++;
        assert(fives == trailing_zeros(n));
        assert(legendre(n, 5) == trailing_zeros(n));
    }
    assert(legendre(10, 2) == 8);     /* 10! = 2^8 * ... */
    printf("p17 OK\n");
    return 0;
}
