/* সমস্যা 03: পূর্ণসংখ্যা কি প্যালিনড্রোম? স্ট্রিং চলবে না।
 *             121 -> হ্যাঁ, -121 -> না, 10 -> না।
 * দক্ষ পদ্ধতি: শুধু দ্বিতীয় অর্ধেক উল্টাও আর প্রথম অর্ধেকের সাথে তুলনা করো
 * - কোনো ওভারফ্লো সম্ভব নয়।
 *   12321: x=1232 r=1 -> x=123 r=12 -> x=12 r=123 (r >= x, থামো)
 *          বিজোড় দৈর্ঘ্য: x-কে r/10-এর সাথে তুলনা -> 12 == 12  হ্যাঁ
 */
#include <stdio.h>
#include <assert.h>

int is_palindrome(int x)
{
    if (x < 0 || (x % 10 == 0 && x != 0)) return 0;   /* ঋণাত্মক, বা শেষে শূন্য */
    int r = 0;
    while (x > r) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return x == r || x == r / 10;                      /* জোড় / বিজোড় দৈর্ঘ্য */
}

int main(void)
{
    assert(is_palindrome(121));
    assert(is_palindrome(12321));
    assert(is_palindrome(0));
    assert(is_palindrome(1221));
    assert(!is_palindrome(-121));
    assert(!is_palindrome(10));
    assert(!is_palindrome(123));
    assert(is_palindrome(2147447412));
    printf("p03 OK\n");
    return 0;
}
