/* সমস্যা 15: s কি t-এর SUBSEQUENCE? (অক্ষর ক্রমে, অবশ্যই নয়
 *             সংলগ্ন)   "ahbgdc"-এ "abc" -> হ্যাঁ,  "axc" -> না
 * Two pointers: i s-এ, j t-তে। শুধু s[i] == t[j] হলে i বাড়াও। O(|t|)
 * বোনাস: তালিকার কতগুলো শব্দ t-এর subsequence তা গোনো।
 */
#include <stdio.h>
#include <assert.h>

int is_subsequence(const char *s, const char *t)
{
    while (*s && *t) {
        if (*s == *t) s++;          /* s-এর এই অক্ষর মিলল */
        t++;
    }
    return *s == '\0';              /* পুরো s মিলল */
}

int main(void)
{
    assert(is_subsequence("abc", "ahbgdc"));
    assert(!is_subsequence("axc", "ahbgdc"));
    assert(is_subsequence("", "abc"));
    assert(!is_subsequence("a", ""));
    const char *words[] = {"a", "bb", "acd", "ace"};
    int c = 0;
    for (int i = 0; i < 4; i++) c += is_subsequence(words[i], "abcde");
    assert(c == 3);
    printf("p15 OK\n");
    return 0;
}
