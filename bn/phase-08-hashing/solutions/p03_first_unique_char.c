/* সমস্যা 03: ঠিক একবার আসা প্রথম অক্ষরের index (না থাকলে -1),
 *             স্ট্রিংয়ে এক pass + 26টি অক্ষরে এক pass-এ:
 *   first_index[c] রাখো (বা c পুনরাবৃত্ত হলে -2); উত্তর = ক্ষুদ্রতম first_index >= 0।
 * কাজের যখন স্ট্রিং বিশাল আর alphabet ছোট।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int first_unique(const char *s)
{
    int first[26];
    for (int c = 0; c < 26; c++) first[c] = -1;            /* -1 কখনো দেখা হয়নি, -2 পুনরাবৃত্ত */
    for (int i = 0; s[i]; i++) {
        int c = s[i] - 'a';
        first[c] = first[c] == -1 ? i : -2;
    }
    int best = -1;
    for (int c = 0; c < 26; c++) if (first[c] >= 0 && (best < 0 || first[c] < best)) best = first[c];
    return best;
}

int main(void)
{
    assert(first_unique("leetcode") == 0 && first_unique("loveleetcode") == 2 && first_unique("aabb") == -1 && first_unique("") == -1);
    char s[300];
    for (int t = 0; t < 5000; t++) {
        int n = rnd(0, 299);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 9));
        s[n] = '\0';
        int want = -1;
        for (int i = 0; i < n && want < 0; i++) { int c = 0; for (int j = 0; j < n; j++) c += s[j] == s[i]; if (c == 1) want = i; }
        assert(first_unique(s) == want);
    }
    printf("p03 OK\n");
    return 0;
}
