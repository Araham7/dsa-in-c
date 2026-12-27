/* Example 03: MANACHER - every palindrome centre in O(n) total.
 *
 * Insert separators so every palindrome has odd length: "abba" -> "#a#b#b#a#".
 * d[i] = radius of the longest palindrome centred at i in the new string.
 * Keep the rightmost palindrome found so far, [c - d[c], c + d[c]]: a position i
 * inside it has a MIRROR 2c - i whose radius we already know - start from that.
 * Each expansion pushes the right edge further, so the total work is O(n).
 * Gives: the longest palindromic substring, and the number of palindromic substrings
 * (sum of (d[i] + 1) / 2 over the transformed string).
 * Real life: DNA analysis (palindromic sequences are restriction sites), and a
 * classic interview "hard".  Checked against expand-around-centre O(n^2).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* returns longest palindrome length; *start = its start in s; *count = number of palindromic substrings */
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
        *count += (d[i] + 1) / 2;                      /* palindromes of the original string centred here */
    }
    *start = (bc - best) / 2;
    return best;                                       /* radius in t = length in s */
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
