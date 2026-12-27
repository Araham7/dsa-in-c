/* Problem 15: Kya s, t ka SUBSEQUENCE hai? (characters kram mein, zaroori nahi
 *             lagaatar)   "ahbgdc" mein "abc" -> haan,  "axc" -> nahi
 * Two pointers: i s par, j t par. i ko sirf tab badhao jab s[i] == t[j]. O(|t|)
 * Bonus: gino ek list ke kitne words t ke subsequences hain.
 */
#include <stdio.h>
#include <assert.h>

int is_subsequence(const char *s, const char *t)
{
    while (*s && *t) {
        if (*s == *t) s++;          /* s ka ye character match hua */
        t++;
    }
    return *s == '\0';              /* poora s match hua */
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
