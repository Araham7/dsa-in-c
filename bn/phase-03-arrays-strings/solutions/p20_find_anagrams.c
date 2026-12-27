/* সমস্যা 20: s-এর ভেতরে p-এর anagram-এর সব শুরুর index (ছোট হাতের)।
 *   s = "cbaebabacd", p = "abc" -> 0 6
 * আকার |p|-এর নির্দিষ্ট window। গণনার পার্থক্য রাখো আর একটি কাউন্টার 'matches' =
 * (26টির মধ্যে) যেসব অক্ষরের গণনা window আর p-তে সমান।
 * প্রতি slide দুটি অক্ষর আপডেট করে -> 26টি গণনা তুলনার বদলে O(|s|)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static void update(int *diff, int *matches, int c, int delta)
{
    if (diff[c] == 0) (*matches)--;     /* মিলছিল, বদলাতে চলেছে */
    diff[c] += delta;
    if (diff[c] == 0) (*matches)++;     /* এখন মেলে */
}

int find_anagrams(const char *s, const char *p, int *out)
{
    int n = (int)strlen(s), m = (int)strlen(p), k = 0;
    if (m == 0 || m > n) return 0;
    int diff[26] = {0}, matches = 26;   /* diff = window গণনা - p গণনা */
    for (int i = 0; i < m; i++) update(diff, &matches, p[i] - 'a', -1);
    for (int i = 0; i < n; i++) {
        update(diff, &matches, s[i] - 'a', +1);
        if (i >= m) update(diff, &matches, s[i - m] - 'a', -1);
        if (i >= m - 1 && matches == 26) out[k++] = i - m + 1;
    }
    return k;
}

int main(void)
{
    int o[200];
    int k = find_anagrams("cbaebabacd", "abc", o);
    assert(k == 2 && o[0] == 0 && o[1] == 6);
    k = find_anagrams("abab", "ab", o);
    assert(k == 3);
    char s[151], p[6];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 150), m = rnd_range(1, 5);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 2));
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd_range(0, 2));
        s[n] = p[m] = '\0';
        k = find_anagrams(s, p, o);
        int w = 0;
        for (int st = 0; st + m <= n; st++) {
            int c[3] = {0}, ok = 1;
            for (int j = 0; j < m; j++) { c[s[st + j] - 'a']++; c[p[j] - 'a']--; }
            for (int j = 0; j < 3; j++) if (c[j]) ok = 0;
            if (ok) assert(w < k && o[w++] == st);
        }
        assert(w == k);
    }
    printf("p20 OK\n");
    return 0;
}
