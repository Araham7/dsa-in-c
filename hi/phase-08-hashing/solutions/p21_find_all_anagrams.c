/* प्रश्न 21: s के अंदर p के anagrams के सभी start indices।
 *   s = "cbaebabacd", p = "abc" -> [0, 6];   s = "abab", p = "ab" -> [0, 1, 2]
 * count[26] के साथ लंबाई |p| की fixed-size window; 'diff' रखें = उन
 * अक्षरों की संख्या जिनकी गिनती p से अलग है। मेल diff == 0 है। O(|s|)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int find_anagrams(const char *s, const char *p, int *out)
{
    int n = (int)strlen(s), m = (int)strlen(p), cnt[26] = {0}, diff = 0, k = 0;
    if (m > n || m == 0) return 0;
    for (int i = 0; i < m; i++) cnt[p[i] - 'a']--;          /* window - p; हर जगह 0 मतलब मेल */
    for (int c = 0; c < 26; c++) diff += cnt[c] != 0;
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';                                  /* s[i] जोड़ें */
        if (cnt[c] == 0) diff++;
        if (++cnt[c] == 0) diff--;
        if (i >= m) {                                        /* s[i-m] हटाएँ */
            int d = s[i - m] - 'a';
            if (cnt[d] == 0) diff++;
            if (--cnt[d] == 0) diff--;
        }
        if (i >= m - 1 && diff == 0) out[k++] = i - m + 1;
    }
    return k;
}

int main(void)
{
    int o[400];
    assert(find_anagrams("cbaebabacd", "abc", o) == 2 && o[0] == 0 && o[1] == 6);
    assert(find_anagrams("abab", "ab", o) == 3 && o[2] == 2);
    char s[300], p[8];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(0, 299), m = rnd(1, 6);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd(0, 2));
        p[m] = '\0';
        int k = find_anagrams(s, p, o), w = 0;
        for (int st = 0; st + m <= n; st++) {
            int c[3] = {0};
            for (int j = 0; j < m; j++) { c[s[st + j] - 'a']++; c[p[j] - 'a']--; }
            if (!c[0] && !c[1] && !c[2]) { assert(w < k && o[w] == st); w++; }
        }
        assert(w == k);
    }
    printf("p21 OK\n");
    return 0;
}
