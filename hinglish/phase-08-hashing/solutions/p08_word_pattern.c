/* Problem 08: Kya words ki string ek letter pattern follow karti hai (ek bijection)?
 *   pattern "abba", "dog cat cat dog" -> haan;  "abba", "dog cat cat fish" -> nahi;
 *   "aaaa", "dog cat cat dog" -> nahi;  "abba", "dog dog dog dog" -> nahi
 * Map letter -> word index (pehla word jisne use use kiya) AUR word -> letter.
 * Words distinct words ki ek chhoti table se pehchaane jaate hain (strcmp).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int word_pattern(const char *pat, const char *s)
{
    char words[64][32];
    int nw = 0, letter_of[64];                          /* har distinct word ko diya gaya letter */
    int word_of[26];
    for (int i = 0; i < 26; i++) word_of[i] = -1;
    const char *p = s;
    for (int i = 0; pat[i]; i++) {
        if (!*p) return 0;                              /* letters se kam words */
        int n = (int)strcspn(p, " ");
        char w[32]; memcpy(w, p, n); w[n] = '\0';
        p += n; if (*p) p++;
        int id = 0;
        while (id < nw && strcmp(words[id], w) != 0) id++;
        if (id == nw) { strcpy(words[nw], w); letter_of[nw] = -1; nw++; }
        int L = pat[i] - 'a';
        if (word_of[L] == -1 && letter_of[id] == -1) { word_of[L] = id; letter_of[id] = L; }
        else if (word_of[L] != id || letter_of[id] != L) return 0;
    }
    return *p == '\0';                                  /* koi extra word nahi bacha */
}

int main(void)
{
    assert(word_pattern("abba", "dog cat cat dog"));
    assert(!word_pattern("abba", "dog cat cat fish"));
    assert(!word_pattern("aaaa", "dog cat cat dog"));
    assert(!word_pattern("abba", "dog dog dog dog"));
    assert(!word_pattern("aaa", "aa aa aa aa"));
    assert(!word_pattern("ab", "x"));
    assert(word_pattern("abc", "b c a"));
    printf("p08 OK\n");
    return 0;
}
