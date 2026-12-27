/* সমস্যা 01: পূর্ণসংখ্যার অঙ্ক গোনো (0 আর ঋণাত্মকসহ)
 *             (a) লুপে, (b) log10-এ, আর ব্যাখ্যা করো (b) কেন ঝুঁকিপূর্ণ।
 * লুপ: O(অঙ্কের সংখ্যা) = O(log n)।
 * log10: n > 0-এ অঙ্ক = floor(log10(n)) + 1। ফ্লোটিং পয়েন্ট 10-এর
 *        ঘাতের কাছের মানে ভুল হতে পারে যখন n বিশাল (> 2^53), তাই লুপ বেশি নিরাপদ।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

int digits_loop(long long n)
{
    if (n == 0) return 1;
    int c = 0;
    while (n != 0) { n /= 10; c++; }   /* ঋণাত্মকেও চলে (0-এর দিকে কাটে) */
    return c;
}

int digits_log(long long n)
{
    if (n == 0) return 1;
    if (n < 0) n = -n;
    return (int)floor(log10((double)n)) + 1;
}

int main(void)
{
    long long t[] = {0, 7, -45, 1000, 999999, 123456789012LL};
    int e[] = {1, 1, 2, 4, 6, 12};
    for (int i = 0; i < 6; i++) {
        assert(digits_loop(t[i]) == e[i]);
        assert(digits_log(t[i]) == e[i]);
    }
    printf("p01 OK\n");
    return 0;
}
