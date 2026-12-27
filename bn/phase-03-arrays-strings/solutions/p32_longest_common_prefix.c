/* সমস্যা 32: স্ট্রিং অ্যারের দীর্ঘতম সাধারণ prefix।
 *   ["flower","flow","flight"] -> "fl",  ["dog","racecar","car"] -> ""
 * উল্লম্ব স্ক্যান: প্রতিটি স্ট্রিংয়ের অক্ষর i তুলনা করো; প্রথম mismatch-এ থামো
 * বা সবচেয়ে ছোট স্ট্রিংয়ের শেষে। O(মোট অক্ষর)।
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
            if (s[k][i] != c) return i;          /* অন্য স্ট্রিংয়ের '\0'-তেও থামে */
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
