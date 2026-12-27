/* সমস্যা 38: *, / বা % ছাড়া দুটি int-এর ভাগ। শূন্যের দিকে কাটো।
 *             INT_MIN / -1-কে INT_MAX-এ সীমিত করো।
 * বাইনারিতে দীর্ঘ ভাগ: বিট k 31 থেকে 0 পর্যন্ত, যদি (divisor << k) বাকি
 * ভাজ্যে ধরে, তা বিয়োগ করো আর ভাগফলের বিট k সেট করো।
 * INT_MIN-এ ওভারফ্লো এড়াতে অঋণাত্মক 64-bit মান নিয়ে কাজ করো।  O(32)
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int divide(int dividend, int divisor)
{
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;
    int negative = (dividend < 0) != (divisor < 0);
    long long a = dividend < 0 ? -(long long)dividend : dividend;
    long long b = divisor  < 0 ? -(long long)divisor  : divisor;
    long long q = 0;
    for (int k = 31; k >= 0; k--) {
        if ((b << k) <= a) {               /* b * 2^k ধরে */
            a -= b << k;
            q |= 1LL << k;
        }
    }
    return (int)(negative ? -q : q);
}

int main(void)
{
    assert(divide(10, 3) == 3);
    assert(divide(7, -3) == -2);
    assert(divide(-7, 2) == -3);
    assert(divide(0, 5) == 0);
    assert(divide(INT_MIN, -1) == INT_MAX);
    assert(divide(INT_MIN, 1) == INT_MIN);
    assert(divide(INT_MAX, 2) == INT_MAX / 2);
    for (int a = -1000; a <= 1000; a += 13)
        for (int b = -50; b <= 50; b++)
            if (b) assert(divide(a, b) == a / b);
    printf("p38 OK\n");
    return 0;
}
