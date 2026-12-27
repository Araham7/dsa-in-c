/*
 * 14_palindromes.c
 * ----------------
 * विषय : केंद्रों के चारों ओर फैलाकर सबसे लंबी palindromic substring। O(n^2), O(1) स्थान।
 *
 * हर पैलिंड्रोम का एक केंद्र होता है: एक अक्षर (विषम लंबाई "aba") या दो अक्षरों
 * के बीच का अंतराल (सम लंबाई "abba")। 2n-1 केंद्र हैं। हर एक से,
 * जब तक दोनों सिरे मेल खाएँ बाहर फैलाएँ।
 *
 *   "babad": 'a'(1) पर केंद्र: b a b -> लंबाई 3 ("bab")
 *            'b'(2) पर केंद्र: a b a -> लंबाई 3 ("aba")
 * (Manacher का एल्गोरिदम इसे O(n) में करता है: Phase 13।)
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

static int expand(const char *s, int n, int l, int r)
{
    while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
    return r - l - 1;                         /* मिले पैलिंड्रोम की लंबाई */
}

/* लंबाई लौटाता है, शुरुआती index *start में */
int longest_palindrome(const char *s, int *start)
{
    int n = (int)strlen(s), best = n ? 1 : 0;
    *start = 0;
    for (int c = 0; c < n; c++) {
        int odd = expand(s, n, c, c);         /* एक अक्षर पर केंद्र */
        int even = expand(s, n, c, c + 1);    /* c और c+1 के बीच केंद्र */
        int len = odd > even ? odd : even;
        if (len > best) {
            best = len;
            *start = c - (len - 1) / 2;
        }
    }
    return best;
}

/* उसी फैलाने के विचार से सभी palindromic substrings गिनें */
int count_palindromes(const char *s)
{
    int n = (int)strlen(s), total = 0;
    for (int c = 0; c < n; c++)
        for (int k = 0; k < 2; k++) {         /* विषम और सम केंद्र */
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
