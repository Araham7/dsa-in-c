/*
 * 14_palindromes.c
 * ----------------
 * Topic : CENTRES KE AAS-PAAS PHAILAKAR sabse lambi palindromic substring. O(n^2), O(1) space.
 *
 * Har palindrome ka ek centre hota hai: ek character (odd length "aba") ya do characters
 * ke beech ka gap (even length "abba"). 2n-1 centres hain. Har ek se,
 * jab tak dono sire match karein bahar phailao.
 *
 *   "babad": 'a'(1) par centre: b a b -> length 3 ("bab")
 *            'b'(2) par centre: a b a -> length 3 ("aba")
 * (Manacher ka algorithm ise O(n) mein karta hai: Phase 13.)
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

static int expand(const char *s, int n, int l, int r)
{
    while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
    return r - l - 1;                         /* mile palindrome ki length */
}

/* length return karta hai, start index *start mein */
int longest_palindrome(const char *s, int *start)
{
    int n = (int)strlen(s), best = n ? 1 : 0;
    *start = 0;
    for (int c = 0; c < n; c++) {
        int odd = expand(s, n, c, c);         /* ek character par centre */
        int even = expand(s, n, c, c + 1);    /* c aur c+1 ke beech centre */
        int len = odd > even ? odd : even;
        if (len > best) {
            best = len;
            *start = c - (len - 1) / 2;
        }
    }
    return best;
}

/* usi phailane ke idea se SAARI palindromic substrings gino */
int count_palindromes(const char *s)
{
    int n = (int)strlen(s), total = 0;
    for (int c = 0; c < n; c++)
        for (int k = 0; k < 2; k++) {         /* odd aur even centres */
            int l = c, r = c + k;
            while (l >= 0 && r < n && s[l] == s[r]) { total++; l--; r++; }
        }
    return total;
}

int main(void)
{
    int st;
    int len = longest_palindrome("babad", &st);
    printf("longest palindrome in babad: %.*s\n", len, "babad" + st);
    assert(len == 3);

    len = longest_palindrome("forgeeksskeegfor", &st);
    printf("longest palindrome in forgeeksskeegfor: %.*s\n", len, "forgeeksskeegfor" + st);
    assert(len == 10 && st == 3);

    assert(count_palindromes("aaa") == 6);    /* a a a aa aa aaa */
    assert(count_palindromes("abc") == 3);
    return 0;
}
