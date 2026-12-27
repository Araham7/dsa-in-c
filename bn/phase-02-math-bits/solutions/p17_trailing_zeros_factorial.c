/* সমস্যা 17: n!-এর শেষে কতগুলো শূন্য?
 *   শেষের শূন্য = একটি উৎপাদক 10 = 2 * 5। 2-এর উৎপাদক প্রচুর, তাই 5 গোনো:
 *   শূন্য = n/5 + n/25 + n/125 + ...   (p = 5-এ Legendre-এর সূত্র)
 *   100! -> 20 + 4 = 24টি শূন্য।  O(log n)
 * সাধারণীকরণ: n!-এ মৌলিক p-এর সূচক = sum n / p^k।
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

    /* ছোট ক্ষেত্রগুলো double দিয়ে n! বের করে যাচাই? নিখুঁত যাচাই ব্যবহার করো:
       উৎপাদক 5 সরাসরি গোনো */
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
