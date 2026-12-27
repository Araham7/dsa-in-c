/* Example 12: EK string ke intervals par palindrome DPs.
 *   (a) kya s[i..j] palindrome hai?  pal[i][j] = s[i]==s[j] && (j - i < 2 || pal[i+1][j-1])
 *   (b) longest palindromic SUBSEQUENCE:
 *       L[i][j] = s[i]==s[j] ? L[i+1][j-1] + 2 : max(L[i+1][j], L[i][j-1])
 *       (LCS(s, reverse(s)) ke barabar - ek achhi jaanch)
 *   (c) MINIMUM CUTS taaki har tukda palindrome ho:
 *       cut[j] = i <= j jahan pal[i][j] ho, par (i == 0 ? 0 : cut[i-1] + 1) ka min
 * (a) aur (b) ko i NEECHE jaate hue bharo (taaki i+1 rows taiyaar hon). O(n^2).
 * Brute force se check kiya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXL 60
static char pal[MAXL][MAXL];
static int L[MAXL][MAXL];

void fill(const char *s, int n)
{
    for (int i = n - 1; i >= 0; i--) for (int j = i; j < n; j++) {
        pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
        if (i == j) L[i][j] = 1;
        else if (s[i] == s[j]) L[i][j] = (i + 1 <= j - 1 ? L[i + 1][j - 1] : 0) + 2;
        else L[i][j] = L[i + 1][j] > L[i][j - 1] ? L[i + 1][j] : L[i][j - 1];
    }
}

int min_cuts(int n)
{
    int cut[MAXL];
    for (int j = 0; j < n; j++) {
        cut[j] = j;                                    /* worst case: har char akela */
        for (int i = 0; i <= j; i++) if (pal[i][j]) { int c = i ? cut[i - 1] + 1 : 0; if (c < cut[j]) cut[j] = c; }
    }
    return cut[n - 1];
}

static int ispal(const char *s, int i, int j) { while (i < j) if (s[i++] != s[j--]) return 0; return 1; }
static int bcuts(const char *s, int start, int n) { if (start == n) return -1; int best = 1 << 30; for (int e = start; e < n; e++) if (ispal(s, start, e)) { int r = 1 + bcuts(s, e + 1, n); if (r < best) best = r; } return best; }

int main(void)
{
    char s[20];
    fill("bbbab", 5); assert(L[0][4] == 4);
    fill("aab", 3);   assert(min_cuts(3) == 1);
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 13);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        fill(s, n);
        for (int i = 0; i < n; i++) for (int j = i; j < n; j++) assert(pal[i][j] == ispal(s, i, j));
        int best = 0;                                  /* brute force se longest palindromic subsequence */
        for (int mask = 1; mask < (1 << n); mask++) {
            char t[20]; int k = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) t[k++] = s[i];
            if (k > best && ispal(t, 0, k - 1)) best = k;
        }
        assert(L[0][n - 1] == best && min_cuts(n) == bcuts(s, 0, n));
    }
    printf("palindrome DPs OK\n");
    return 0;
}
