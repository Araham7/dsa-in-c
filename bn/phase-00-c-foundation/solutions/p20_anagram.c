/* সমস্যা 20: দুটি ছোট হাতের স্ট্রিং অ্যানাগ্রাম কিনা যাচাই করো।
 *             "listen" / "silent" -> হ্যাঁ,  "rat" / "car" -> না
 * পদ্ধতি: 26টি কাউন্টারের ফ্রিকোয়েন্সি অ্যারে। a-র ক্যারেক্টারে +1,
 *           b-র ক্যারেক্টারে -1। অ্যানাগ্রাম <=> সব কাউন্টার 0-তে শেষ।
 *           অক্ষরের ইনডেক্স = c - 'a'।
 * সময় O(n), জায়গা O(26) = O(1)
 */
#include <stdio.h>
#include <assert.h>

int is_anagram(const char *a, const char *b)
{
    int freq[26] = {0};
    for (; *a; a++) freq[*a - 'a']++;
    for (; *b; b++) freq[*b - 'a']--;
    for (int i = 0; i < 26; i++)
        if (freq[i] != 0) return 0;
    return 1;
}

int main(void)
{
    assert(is_anagram("listen", "silent"));
    assert(is_anagram("anagram", "nagaram"));
    assert(!is_anagram("rat", "car"));
    assert(!is_anagram("ab", "abb"));       /* ভিন্ন দৈর্ঘ্য */
    printf("p20 OK\n");
    return 0;
}
