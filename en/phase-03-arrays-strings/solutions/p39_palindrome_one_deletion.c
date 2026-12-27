/* Problem 39: Can s become a palindrome by deleting AT MOST one character?
 *   "aba" -> yes, "abca" -> yes (delete 'c' or 'b'), "abc" -> no
 * Two pointers from the ends. At the FIRST mismatch (l, r) we must delete one of
 * them: check whether s[l+1..r] or s[l..r-1] is a palindrome. O(n)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static int is_pal(const char *s, int l, int r)
{
    while (l < r) if (s[l++] != s[r--]) return 0;
    return 1;
}

int valid_palindrome(const char *s)
{
    int l = 0, r = (int)strlen(s) - 1;
    while (l < r) {
        if (s[l] != s[r]) return is_pal(s, l + 1, r) || is_pal(s, l, r - 1);
        l++; r--;
    }
    return 1;
}

int main(void)
{
    assert(valid_palindrome("aba") && valid_palindrome("abca") && !valid_palindrome("abc"));
    assert(valid_palindrome("") && valid_palindrome("deeee"));
    char s[31], t[31];
    for (int it = 0; it < 3000; it++) {
        int n = rnd_range(0, 30);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 1));
        s[n] = '\0';
        int want = is_pal(s, 0, n - 1);
        for (int d = 0; d < n && !want; d++) {       /* brute: try deleting each position */
            int k = 0;
            for (int i = 0; i < n; i++) if (i != d) t[k++] = s[i];
            t[k] = '\0';
            want = is_pal(t, 0, k - 1);
        }
        assert(valid_palindrome(s) == want);
    }
    printf("p39 OK\n");
    return 0;
}
