/* प्रश्न 15: क्या s, t का SUBSEQUENCE है? (अक्षर क्रम में, ज़रूरी नहीं
 *             लगातार)   "ahbgdc" में "abc" -> हाँ,  "axc" -> नहीं
 * Two pointers: i s पर, j t पर। i को सिर्फ़ तब बढ़ाएँ जब s[i] == t[j]। O(|t|)
 * बोनस: गिनें एक सूची के कितने शब्द t के subsequence हैं।
 */
#include <stdio.h>
#include <assert.h>

int is_subsequence(const char *s, const char *t)
{
    while (*s && *t) {
        if (*s == *t) s++;          /* s का यह अक्षर मेल खाया */
        t++;
    }
    return *s == '\0';              /* पूरा s मेल खाया */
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
