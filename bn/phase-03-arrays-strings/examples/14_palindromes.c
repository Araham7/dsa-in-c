/*
 * 14_palindromes.c
 * ----------------
 * বিষয় : কেন্দ্রের চারপাশে ছড়িয়ে দীর্ঘতম palindromic substring। O(n^2), O(1) জায়গা।
 *
 * প্রতিটি প্যালিনড্রোমের একটি কেন্দ্র: একটি অক্ষর (বিজোড় দৈর্ঘ্য "aba") বা দুটি অক্ষরের
 * মাঝের ফাঁক (জোড় দৈর্ঘ্য "abba")। 2n-1টি কেন্দ্র। প্রতিটি থেকে,
 * দুই প্রান্ত মিললে বাইরে ছড়াও।
 *
 *   "babad": 'a'(1)-এ কেন্দ্র: b a b -> দৈর্ঘ্য 3 ("bab")
 *            'b'(2)-এ কেন্দ্র: a b a -> দৈর্ঘ্য 3 ("aba")
 * (Manacher-এর অ্যালগরিদম এটা O(n)-এ করে: Phase 13।)
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

static int expand(const char *s, int n, int l, int r)
{
    while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
    return r - l - 1;                         /* পাওয়া প্যালিনড্রোমের দৈর্ঘ্য */
}

/* দৈর্ঘ্য ফেরত দেয়, শুরুর index *start-এ */
int longest_palindrome(const char *s, int *start)
{
    int n = (int)strlen(s), best = n ? 1 : 0;
    *start = 0;
    for (int c = 0; c < n; c++) {
        int odd = expand(s, n, c, c);         /* একটি অক্ষরে কেন্দ্র */
        int even = expand(s, n, c, c + 1);    /* c আর c+1-এর মাঝে কেন্দ্র */
        int len = odd > even ? odd : even;
        if (len > best) {
            best = len;
            *start = c - (len - 1) / 2;
        }
    }
    return best;
}

/* একই ছড়ানোর ভাবনায় সব palindromic substring গোনো */
int count_palindromes(const char *s)
{
    int n = (int)strlen(s), total = 0;
    for (int c = 0; c < n; c++)
        for (int k = 0; k < 2; k++) {         /* বিজোড় আর জোড় কেন্দ্র */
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
