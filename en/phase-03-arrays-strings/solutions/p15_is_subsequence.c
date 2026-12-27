/* Problem 15: Is s a SUBSEQUENCE of t? (characters in order, not necessarily
 *             contiguous)   "abc" in "ahbgdc" -> yes,  "axc" -> no
 * Two pointers: i over s, j over t. Advance i only when s[i] == t[j]. O(|t|)
 * Bonus: count how many words of a list are subsequences of t.
 */
#include <stdio.h>
#include <assert.h>

int is_subsequence(const char *s, const char *t)
{
    while (*s && *t) {
        if (*s == *t) s++;          /* matched this character of s */
        t++;
    }
    return *s == '\0';              /* all of s matched */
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
