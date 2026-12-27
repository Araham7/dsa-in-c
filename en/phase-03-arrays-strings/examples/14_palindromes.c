/*
 * 14_palindromes.c
 * ----------------
 * Topic : Longest palindromic substring by EXPANDING AROUND CENTRES. O(n^2), O(1) space.
 *
 * Every palindrome has a centre: a character (odd length "aba") or a gap between
 * two characters (even length "abba"). There are 2n-1 centres. From each one,
 * expand outward while both ends match.
 *
 *   "babad": centre at 'a'(1): b a b -> length 3 ("bab")
 *            centre at 'b'(2): a b a -> length 3 ("aba")
 * (Manacher's algorithm does it in O(n): Phase 13.)
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

static int expand(const char *s, int n, int l, int r)
{
    while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
    return r - l - 1;                         /* length of the palindrome found */
}

/* returns length, start index in *start */
int longest_palindrome(const char *s, int *start)
{
    int n = (int)strlen(s), best = n ? 1 : 0;
    *start = 0;
    for (int c = 0; c < n; c++) {
        int odd = expand(s, n, c, c);         /* centre on a character */
        int even = expand(s, n, c, c + 1);    /* centre between c and c+1 */
        int len = odd > even ? odd : even;
        if (len > best) {
            best = len;
            *start = c - (len - 1) / 2;
        }
    }
    return best;
}

/* count ALL palindromic substrings with the same expansion idea */
int count_palindromes(const char *s)
{
    int n = (int)strlen(s), total = 0;
    for (int c = 0; c < n; c++)
        for (int k = 0; k < 2; k++) {         /* odd and even centres */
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
