/* উদাহরণ 03: MANACHER - প্রতিটি palindrome centre মোট O(n)-এ।
 *
 * Separator বসাও যাতে প্রতিটি palindrome-এর দৈর্ঘ্য বিজোড় হয়: "abba" -> "#a#b#b#a#"।
 * d[i] = নতুন স্ট্রিংয়ে i-কেন্দ্রিক দীর্ঘতম palindrome-এর radius।
 * এখন পর্যন্ত পাওয়া সবচেয়ে ডানের palindrome [c - d[c], c + d[c]] রাখো: তার ভেতরে অবস্থান i-এর
 * একটি MIRROR 2c - i যার radius জানা - সেখান থেকে শুরু করো।
 * প্রতিটি বিস্তার ডান প্রান্ত আরও ঠেলে, তাই মোট কাজ O(n)।
 * দেয়: দীর্ঘতম palindromic substring, আর palindromic substring-এর সংখ্যা
 * (রূপান্তরিত স্ট্রিংয়ে (d[i] + 1) / 2-এর যোগফল)।
 * বাস্তব জীবন: DNA analysis (palindromic sequence হলো restriction site), আর একটি
 * চিরাচরিত interview "hard"।  Expand-around-centre O(n^2) দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* দীর্ঘতম palindrome-এর দৈর্ঘ্য ফেরত দেয়; *start = s-এ তার শুরু; *count = palindromic substring-এর সংখ্যা */
int manacher(const char *s, int *start, long long *count)
{
    int n = (int)strlen(s), m = 2 * n + 1, d[4001];
    char t[4001];
    for (int i = 0; i < m; i++) t[i] = i % 2 ? s[i / 2] : '#';
    int c = 0, r = 0, best = 0, bc = 0;
    *count = 0;
    for (int i = 0; i < m; i++) {
        d[i] = i < r ? (d[2 * c - i] < r - i ? d[2 * c - i] : r - i) : 0;   /* mirror */
        while (i - d[i] - 1 >= 0 && i + d[i] + 1 < m && t[i - d[i] - 1] == t[i + d[i] + 1]) d[i]++;
        if (i + d[i] > r) { c = i; r = i + d[i]; }
        if (d[i] > best) { best = d[i]; bc = i; }
        *count += (d[i] + 1) / 2;                      /* এখানে কেন্দ্রিক মূল স্ট্রিংয়ের palindrome */
    }
    *start = (bc - best) / 2;
    return best;                                       /* t-তে radius = s-এ দৈর্ঘ্য */
}

int main(void)
{
    int st;
    long long cnt;
    assert(manacher("babad", &st, &cnt) == 3 && manacher("cbbd", &st, &cnt) == 2 && st == 1);
    manacher("aaa", &st, &cnt); assert(cnt == 6);
    char s[2001];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, it < 1900 ? 60 : 2000);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 1));
        s[n] = '\0';
        int best = 0; long long total = 0;
        for (int c = 0; c < n; c++) for (int odd = 0; odd < 2; odd++) {
            int l = c, r = odd ? c : c + 1;
            while (l >= 0 && r < n && s[l] == s[r]) { total++; if (r - l + 1 > best) best = r - l + 1; l--; r++; }
        }
        int L = manacher(s, &st, &cnt);
        assert(L == best && cnt == total);
        for (int i = 0; i < L / 2; i++) assert(s[st + i] == s[st + L - 1 - i]);
    }
    printf("Manacher OK\n");
    return 0;
}
