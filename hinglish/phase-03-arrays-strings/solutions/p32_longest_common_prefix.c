/* Problem 32: Strings ke array ka sabse lamba common prefix.
 *   ["flower","flow","flight"] -> "fl",  ["dog","racecar","car"] -> ""
 * Vertical scan: har string ka character i compare karo; pehle mismatch par ruko
 * ya sabse chhoti string ke aakhir par. O(kul characters).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int lcp(const char **s, int n)
{
    if (n == 0) return 0;
    for (int i = 0; ; i++) {
        char c = s[0][i];
        if (c == '\0') return i;
        for (int k = 1; k < n; k++)
            if (s[k][i] != c) return i;          /* kisi aur string ke '\0' par bhi rukta hai */
    }
}

int main(void)
{
    const char *a[] = {"flower", "flow", "flight"};
    const char *b[] = {"dog", "racecar", "car"};
    const char *c[] = {"interview", "internet", "interval", "internal"};
    const char *d[] = {"alone"};
    assert(lcp(a, 3) == 2 && lcp(b, 3) == 0 && lcp(c, 4) == 5 && lcp(d, 1) == 5);
    printf("LCP of {interview, internet, interval, internal} = %.*s\np32 OK\n", lcp(c, 4), c[0]);
    return 0;
}
