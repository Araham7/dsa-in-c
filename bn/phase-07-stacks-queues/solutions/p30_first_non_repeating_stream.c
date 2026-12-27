/* সমস্যা 30: অক্ষর একে একে আসে। প্রতিটির পর, এ পর্যন্ত ঠিক একবার আসা
 *             প্রথম অক্ষর print করো (না থাকলে '#')।
 *   "aabc" -> "a#bb"
 * count[26] আর প্রার্থীর queue রাখো; front-এর গণনা > 1 থাকলে front থেকে
 * pop করো। প্রতিটি অক্ষর queue-তে একবার ঢোকে/বেরোয় -> মোট O(n)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void first_unique(const char *s, char *out)
{
    int cnt[26] = {0};
    char q[4096]; int head = 0, tail = 0;
    int i = 0;
    for (; s[i]; i++) {
        int c = s[i] - 'a';
        if (++cnt[c] == 1) q[tail++] = s[i];
        while (head < tail && cnt[q[head] - 'a'] > 1) head++;
        out[i] = head < tail ? q[head] : '#';
    }
    out[i] = '\0';
}

int main(void)
{
    char out[4096], s[4096];
    first_unique("aabc", out); assert(strcmp(out, "a#bb") == 0);
    first_unique("zz", out);   assert(strcmp(out, "z#") == 0);
    for (int t = 0; t < 200; t++) {
        int n = rnd(1, 300);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 5));
        s[n] = '\0';
        first_unique(s, out);
        for (int i = 0; i < n; i++) {                /* brute: প্রথম count-1 char-এর জন্য prefix scan করো */
            char want = '#';
            for (int j = 0; j <= i && want == '#'; j++) {
                int c = 0;
                for (int k = 0; k <= i; k++) c += s[k] == s[j];
                if (c == 1) want = s[j];
            }
            assert(out[i] == want);
        }
    }
    printf("p30 OK\n");
    return 0;
}
