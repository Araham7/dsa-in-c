/*
 * 17_z_algorithm.c
 * ----------------
 * Topic : Z-algorithm. Z[i] = length of the longest substring starting at i
 *         that is also a PREFIX of s. Computed for all i in O(n).
 *
 *   s = a a b x a a b
 *   Z = - 1 0 0 3 1 0        (Z[4] = 3 because "aab" matches the prefix "aab")
 *
 * It keeps a window [l, r) = the rightmost segment known to match the prefix.
 * For i inside the window, Z[i] is at least min(r - i, Z[i - l]) for free;
 * then extend by direct comparison. r only moves right -> O(n) total.
 *
 * Pattern matching: compute Z on  pattern + '$' + text ; every i with
 * Z[i] == m marks a match.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void z_function(const char *s, int n, int *z)
{
    z[0] = n;
    int l = 0, r = 0;                          /* [l, r) matches s[0 .. r-l) */
    for (int i = 1; i < n; i++) {
        z[i] = 0;
        if (i < r) z[i] = (r - i < z[i - l]) ? r - i : z[i - l];   /* reuse */
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;      /* extend */
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
}

int z_search(const char *t, const char *p, int *pos)
{
    int n = (int)strlen(t), m = (int)strlen(p), L = n + m + 1, count = 0;
    char *s = malloc(L + 1);
    int *z = malloc(L * sizeof *z);
    if (!s || !z) { free(s); free(z); return -1; }
    memcpy(s, p, m);
    s[m] = '\1';                               /* separator that occurs in neither string */
    memcpy(s + m + 1, t, n);
    s[L] = '\0';
    z_function(s, L, z);
    for (int i = m + 1; i < L; i++)
        if (z[i] >= m) pos[count++] = i - m - 1;
    free(s);
    free(z);
    return count;
}

int main(void)
{
    const char *s = "aabxaab";
    int z[7];
    z_function(s, 7, z);
    printf("Z of aabxaab:");
    for (int i = 0; i < 7; i++) printf(" %d", z[i]);
    printf("\n");
    assert(z[1] == 1 && z[4] == 3 && z[5] == 1);

    int pos[16];
    int c = z_search("abababab", "aba", pos);
    printf("\"aba\" in \"abababab\": %d matches\n", c);
    assert(c == 3 && pos[2] == 4);
    return 0;
}
