/* Problem 21: Longest repeating character replacement. You may change at most k
 *             characters. Longest substring of ONE repeated letter you can get?
 *   "AABABBA", k = 1 -> 4  ("AABA" -> "AAAA" or "ABBB")
 * Window is valid if  (window length) - (count of its most frequent letter) <= k.
 * Track maxf = highest count seen. maxf never needs to DECREASE: a smaller maxf
 * can't produce a longer answer, so the window just slides instead of shrinking.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

int character_replacement(const char *s, int k)
{
    int count[26] = {0}, l = 0, maxf = 0, best = 0;
    for (int r = 0; s[r]; r++) {
        int c = ++count[s[r] - 'A'];
        if (c > maxf) maxf = c;
        while ((r - l + 1) - maxf > k) count[s[l++] - 'A']--;
        if (r - l + 1 > best) best = r - l + 1;
    }
    return best;
}

int main(void)
{
    assert(character_replacement("ABAB", 2) == 4);
    assert(character_replacement("AABABBA", 1) == 4);
    char s[101];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 100), k = rnd_range(0, 4), best = 0;
        for (int i = 0; i < n; i++) s[i] = (char)('A' + rnd_range(0, 2));
        s[n] = '\0';
        for (int l = 0; l < n; l++) {
            int c[3] = {0}, mf = 0;
            for (int r = l; r < n; r++) {
                if (++c[s[r] - 'A'] > mf) mf = c[s[r] - 'A'];
                if ((r - l + 1) - mf <= k && r - l + 1 > best) best = r - l + 1;
            }
        }
        assert(character_replacement(s, k) == best);
    }
    printf("p21 OK\n");
    return 0;
}
