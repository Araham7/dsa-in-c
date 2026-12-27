/* Problem 18: Bina dohraaye characters wale sabse lambe substring ki lambai.
 *   "abcabcbb" -> 3;  "bbbbb" -> 1;  "pwwkew" -> 3;  "abba" -> 2
 * Sliding window + last[c] = character c ka aakhri index.
 * Jab s[i] window ke andar dekha gaya ho, left edge ko uske paar kudao:
 *   left = max(left, last[c] + 1)       (max! "abba" dikhata hai kyun)
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int longest_unique(const char *s)
{
    int last[256], left = 0, best = 0;
    for (int i = 0; i < 256; i++) last[i] = -1;
    for (int i = 0; s[i]; i++) {
        int c = (unsigned char)s[i];
        if (last[c] + 1 > left) left = last[c] + 1;
        last[c] = i;
        if (i - left + 1 > best) best = i - left + 1;
    }
    return best;
}

int main(void)
{
    assert(longest_unique("abcabcbb") == 3 && longest_unique("bbbbb") == 1 && longest_unique("pwwkew") == 3);
    assert(longest_unique("abba") == 2 && longest_unique("") == 0 && longest_unique(" ") == 1);
    char s[400];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(0, 399);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 7));
        s[n] = '\0';
        int want = 0;
        for (int l = 0; l < n; l++) {
            int seen[26] = {0};
            for (int r = l; r < n && !seen[s[r] - 'a']; r++) { seen[s[r] - 'a'] = 1; if (r - l + 1 > want) want = r - l + 1; }
        }
        assert(longest_unique(s) == want);
    }
    printf("p18 OK\n");
    return 0;
}
