/* সমস্যা 17: স্ট্রিং প্যালিনড্রোম কিনা যাচাই করো, কেস আর সব
 *             অক্ষর-অঙ্ক নয় এমন ক্যারেক্টার উপেক্ষা করে।
 *             "A man, a plan, a canal: Panama" -> true
 * পদ্ধতি: দুই প্রান্ত থেকে দুটি পয়েন্টার; অকাজের বাদ দাও; ছোট হাতের তুলনা করো।
 * সময় O(n), জায়গা O(1)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static int is_alnum(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}
static char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

int is_palindrome(const char *s)
{
    size_t n = strlen(s);
    if (n == 0) return 1;
    const char *l = s, *r = s + n - 1;
    while (l < r) {
        if (!is_alnum(*l)) { l++; continue; }   /* বাঁ দিকের অকাজের বাদ দাও  */
        if (!is_alnum(*r)) { r--; continue; }   /* ডান দিকের অকাজের বাদ দাও */
        if (lower(*l) != lower(*r)) return 0;
        l++;
        r--;
    }
    return 1;
}

int main(void)
{
    assert(is_palindrome("A man, a plan, a canal: Panama"));
    assert(is_palindrome("racecar"));
    assert(!is_palindrome("race a car"));
    assert(is_palindrome(""));
    assert(is_palindrome(".,"));
    printf("p17 OK\n");
    return 0;
}
