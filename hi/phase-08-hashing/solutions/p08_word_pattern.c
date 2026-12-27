/* प्रश्न 08: क्या शब्दों की स्ट्रिंग एक अक्षर pattern का पालन करती है (एक bijection)?
 *   pattern "abba", "dog cat cat dog" -> हाँ;  "abba", "dog cat cat fish" -> नहीं;
 *   "aaaa", "dog cat cat dog" -> नहीं;  "abba", "dog dog dog dog" -> नहीं
 * Map अक्षर -> शब्द index (पहला शब्द जिसने उसे इस्तेमाल किया) और शब्द -> अक्षर।
 * शब्द distinct शब्दों की एक छोटी table से पहचाने जाते हैं (strcmp)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int word_pattern(const char *pat, const char *s)
{
    char words[64][32];
    int nw = 0, letter_of[64];                          /* हर distinct शब्द को दिया गया अक्षर */
    int word_of[26];
    for (int i = 0; i < 26; i++) word_of[i] = -1;
    const char *p = s;
    for (int i = 0; pat[i]; i++) {
        if (!*p) return 0;                              /* अक्षरों से कम शब्द */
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
    return *p == '\0';                                  /* कोई अतिरिक्त शब्द नहीं बचा */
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
