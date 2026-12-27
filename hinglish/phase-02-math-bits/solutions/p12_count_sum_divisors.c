/* Problem 12: Divisors ki sankhya d(n) aur divisors ka jod sigma(n),
 *             (a) 1..n par brute force se, (b) jodiyon se O(sqrt n) mein,
 *             (c) prime factorisation formula se. Teeno ek jaise hone chahiye.
 */
#include <stdio.h>
#include <assert.h>

void brute(long long n, long long *cnt, long long *sum)
{
    *cnt = *sum = 0;
    for (long long d = 1; d <= n; d++) if (n % d == 0) { (*cnt)++; *sum += d; }
}

void pairs(long long n, long long *cnt, long long *sum)
{
    *cnt = *sum = 0;
    for (long long d = 1; d * d <= n; d++) {
        if (n % d) continue;
        (*cnt)++; *sum += d;
        if (d != n / d) { (*cnt)++; *sum += n / d; }
    }
}

void formula(long long n, long long *cnt, long long *sum)
{
    *cnt = *sum = 1;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p) continue;
        int e = 0;
        long long pk = 1, s = 1;
        while (n % p == 0) { n /= p; e++; pk *= p; s += pk; }
        *cnt *= (e + 1);
        *sum *= s;                          /* 1 + p + ... + p^e */
    }
    if (n > 1) { *cnt *= 2; *sum *= (1 + n); }
}

int main(void)
{
    for (long long n = 1; n <= 3000; n++) {
        long long c1, s1, c2, s2, c3, s3;
        brute(n, &c1, &s1); pairs(n, &c2, &s2); formula(n, &c3, &s3);
        assert(c1 == c2 && c2 == c3 && s1 == s2 && s2 == s3);
    }
    long long c, s;
    formula(735134400LL, &c, &s);
    printf("735134400 has %lld divisors\n", c);   /* bahut composite: 1344 */
    assert(c == 1344);
    printf("p12 OK\n");
    return 0;
}
