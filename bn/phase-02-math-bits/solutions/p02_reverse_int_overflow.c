/* সমস্যা 02: 32-bit int-এর অঙ্ক উল্টাও। ফল int-এ না ধরলে
 *             0 ফেরত দাও। চিহ্ন রাখো: -123 -> -321, 120 -> 21।
 * পদ্ধতি: r = r*10 + d, কিন্তু তার আগে যাচাই করো r যেন int পরিসরের বাইরে না যায়:
 *   if r > INT_MAX/10  (or r == INT_MAX/10 and d > 7) -> overflow
 *   if r < INT_MIN/10  (or r == INT_MIN/10 and d < -8) -> overflow
 * ঋণাত্মক n নিয়ে সরাসরি কাজ: C-তে ঋণাত্মক n-এ n % 10 ঋণাত্মক।
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int reverse_int(int n)
{
    int r = 0;
    while (n != 0) {
        int d = n % 10;                           /* n = -123-এ -3 */
        n /= 10;
        if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) return 0;
        if (r < INT_MIN / 10 || (r == INT_MIN / 10 && d < -8)) return 0;
        r = r * 10 + d;
    }
    return r;
}

int main(void)
{
    assert(reverse_int(123) == 321);
    assert(reverse_int(-123) == -321);
    assert(reverse_int(120) == 21);
    assert(reverse_int(0) == 0);
    assert(reverse_int(1534236469) == 0);         /* 9646324351 ওভারফ্লো করে */
    assert(reverse_int(-2147483648) == 0);
    assert(reverse_int(1463847412) == 2147483641);/* ঠিক ধরে যায় */
    printf("p02 OK\n");
    return 0;
}
