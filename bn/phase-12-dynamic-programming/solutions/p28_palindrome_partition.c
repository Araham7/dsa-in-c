/* সমস্যা 28: Palindrome partitioning II: ন্যূনতম cut যাতে প্রতিটি টুকরো palindrome
 *             - O(n^2) সময় আর O(n) বাড়তি মেমরিতে EXPAND-AROUND-CENTRE কৌশলে।
 *   "aab" -> 1 ("aa" | "b")
 * cut[i] = prefix s[0..i)-এর min cut। প্রতিটি centre-এর জন্য যতক্ষণ দুই
 * প্রান্ত মেলে বাড়াও; পাওয়া প্রতিটি palindrome s[l..r] cut[r+1] = min(cut[r+1], cut[l] + 1) update করে।
 * (cut[0] = -1 যাতে palindrome prefix-এ 0 cut লাগে।)  কোনো n x n table লাগে না।
 * সব cut অবস্থানে brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int min_cut(const char *s)
{
    int n = (int)strlen(s), cut[2001];
    for (int i = 0; i <= n; i++) cut[i] = i - 1;       /* worst: প্রতিটি char একা */
    for (int c = 0; c < n; c++) {
        for (int l = c, r = c; l >= 0 && r < n && s[l] == s[r]; l--, r++)          /* বিজোড় দৈর্ঘ্য */
            if (cut[l] + 1 < cut[r + 1]) cut[r + 1] = cut[l] + 1;
        for (int l = c, r = c + 1; l >= 0 && r < n && s[l] == s[r]; l--, r++)      /* জোড় দৈর্ঘ্য */
            if (cut[l] + 1 < cut[r + 1]) cut[r + 1] = cut[l] + 1;
    }
    return cut[n];
}

static int ispal(const char *s, int i, int j) { while (i < j) if (s[i++] != s[j--]) return 0; return 1; }

int main(void)
{
    assert(min_cut("aab") == 1 && min_cut("a") == 0 && min_cut("ab") == 1 && min_cut("abacaba") == 0);
    char s[20];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 14);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        int best = n - 1;
        for (int mask = 0; mask < (1 << (n - 1)); mask++) {   /* bit i = অবস্থান i-এর পরে cut */
            int start = 0, ok = 1;
            for (int i = 0; i < n && ok; i++) if (i == n - 1 || (mask >> i & 1)) { if (!ispal(s, start, i)) ok = 0; start = i + 1; }
            if (ok && __builtin_popcount(mask) < best) best = __builtin_popcount(mask);
        }
        assert(min_cut(s) == best);
    }
    printf("p28 OK\n");
    return 0;
}
