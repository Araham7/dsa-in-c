/* Problem 34: Split a string into pieces that are ALL palindromes; list every
 *             way.  "aab" -> [a,a,b] [aa,b]
 * Choice at each step: where the next piece ends (end = start .. n-1);
 * allowed only if s[start..end] is a palindrome.
 * Precompute pal[i][j] (O(n^2)) so each check is O(1).
 * Count cross-check: brute force over all 2^(n-1) cut patterns.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

#define MX 16
static char s[MX + 1];
static int n, pal[MX][MX];
static long long count;

void partition(int start)
{
    if (start == n) { count++; return; }
    for (int end = start; end < n; end++)
        if (pal[start][end]) partition(end + 1);
}

void build(void)
{
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++)
            pal[i][j] = (s[i] == s[j]) && (j - i < 2 || pal[i + 1][j - 1]);
}

int is_pal(int i, int j) { while (i < j) if (s[i++] != s[j--]) return 0; return 1; }

int main(void)
{
    strcpy(s, "aab"); n = 3; build(); count = 0; partition(0); assert(count == 2);
    for (int t = 0; t < 300; t++) {
        n = rnd_range(1, MX);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 1));
        s[n] = 0;
        build();
        count = 0; partition(0);
        long long want = 0;
        for (int cuts = 0; cuts < (1 << (n - 1)); cuts++) {   /* bit i = cut after position i */
            int ok = 1, start = 0;
            for (int i = 0; i < n && ok; i++)
                if (i == n - 1 || (cuts >> i & 1)) { ok = is_pal(start, i); start = i + 1; }
            want += ok;
        }
        assert(count == want);
    }
    printf("p34 OK\n");
    return 0;
}
