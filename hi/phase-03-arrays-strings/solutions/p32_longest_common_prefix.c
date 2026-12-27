/* प्रश्न 32: स्ट्रिंग के ऐरे का सबसे लंबा साझा prefix।
 *   ["flower","flow","flight"] -> "fl",  ["dog","racecar","car"] -> ""
 * ऊर्ध्वाधर स्कैन: हर स्ट्रिंग का अक्षर i की तुलना करें; पहले mismatch पर रुकें
 * या सबसे छोटी स्ट्रिंग के अंत पर। O(कुल अक्षर)।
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
            if (s[k][i] != c) return i;          /* किसी और स्ट्रिंग के '\0' पर भी रुकता है */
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
