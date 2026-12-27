/* Example 03: MANACHER - har palindrome centre kul O(n) mein.
 *
 * Separators daalo taaki har palindrome ki lambai odd ho: "abba" -> "#a#b#b#a#".
 * d[i] = nayi string mein i par centred sabse lambe palindrome ka radius.
 * Ab tak mila sabse right palindrome [c - d[c], c + d[c]] rakho: uske andar position i
 * ka ek MIRROR 2c - i hai jiska radius hume pata hai - wahan se shuru karo.
 * Har expansion right edge ko aage dhakelta hai, isliye kul kaam O(n) hai.
 * Deta hai: sabse lamba palindromic substring, aur palindromic substrings ki sankhya
 * (transformed string par (d[i] + 1) / 2 ka sum).
 * Asli zindagi: DNA analysis (palindromic sequences restriction sites hain), aur ek
 * classic interview "hard".  Expand-around-centre O(n^2) se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* sabse lambe palindrome ki lambai return karta hai; *start = s mein uski shuruaat; *count = palindromic substrings ki sankhya */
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
        *count += (d[i] + 1) / 2;                      /* yahan centred original string ke palindromes */
    }
    *start = (bc - best) / 2;
    return best;                                       /* t mein radius = s mein lambai */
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
