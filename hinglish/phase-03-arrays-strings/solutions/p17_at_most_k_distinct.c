/* Problem 17: ZYADA SE ZYADA k alag characters wali sabse lambi substring.
 *   "eceba", k = 2 -> 3 ("ece");  "aa", k = 1 -> 2
 * count[256] aur ek 'distinct' counter ke saath variable window.
 *   s[r] jodo: agar uski count 0 -> 1 jaaye, distinct++
 *   jab tak distinct > k: s[l] hatao; agar uski count 1 -> 0 jaaye, distinct--
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

int longest_k_distinct(const char *s, int k)
{
    int count[256] = {0}, distinct = 0, l = 0, best = 0;
    for (int r = 0; s[r]; r++) {
        if (count[(unsigned char)s[r]]++ == 0) distinct++;
        while (distinct > k)
            if (--count[(unsigned char)s[l++]] == 0) distinct--;
        if (r - l + 1 > best) best = r - l + 1;
    }
    return best;
}

int main(void)
{
    assert(longest_k_distinct("eceba", 2) == 3);
    assert(longest_k_distinct("aa", 1) == 2);
    assert(longest_k_distinct("abc", 0) == 0);
    char s[121];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(0, 120), k = rnd_range(0, 4);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 4));
        s[n] = '\0';
        int best = 0;
        for (int l = 0; l < n; l++) {
            int seen[5] = {0}, d = 0;
            for (int r = l; r < n; r++) {
                if (!seen[s[r] - 'a']++) d++;
                if (d > k) break;
                if (r - l + 1 > best) best = r - l + 1;
            }
        }
        assert(longest_k_distinct(s, k) == best);
    }
    printf("p17 OK\n");
    return 0;
}
