/*
 * 15_kmp.c
 * --------
 * Topic : Knuth-Morris-Pratt (KMP) pattern matching in O(n + m).
 *
 * The naive matcher restarts from scratch after a mismatch: O(n*m) worst case
 * (text "aaaa...ab", pattern "aaab"). KMP never moves backwards in the text.
 *
 * PREFIX FUNCTION (failure function):
 *   pi[i] = length of the longest PROPER prefix of p[0..i] that is also a
 *           suffix of p[0..i].
 *
 *   p   =  a  b  a  b  a  c  a
 *   pi  =  0  0  1  2  3  0  1
 *   e.g. p[0..4] = "ababa": prefix "aba" == suffix "aba" -> pi[4] = 3
 *
 * On a mismatch after matching j characters, we know the text ends with
 * p[0..j-1], so we can continue as if we had matched pi[j-1] characters -
 * no need to re-read the text.
 *
 * Trick: running the prefix function on  pattern + '#' + text  finds every
 * position where pi == m: those are matches.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    int k = 0;                                /* length of the current matched prefix */
    for (int i = 1; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];   /* fall back */
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
}

/* prints and counts all occurrences of p in t */
int kmp_search(const char *t, const char *p, int *positions)
{
    int n = (int)strlen(t), m = (int)strlen(p), count = 0;
    if (m == 0) return 0;
    int *pi = malloc(m * sizeof *pi);
    if (!pi) return -1;
    prefix_function(p, m, pi);
    int j = 0;                                /* characters of p matched so far */
    for (int i = 0; i < n; i++) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];   /* mismatch: shift pattern */
        if (t[i] == p[j]) j++;
        if (j == m) {                         /* full match ending at i */
            positions[count++] = i - m + 1;
            j = pi[j - 1];                    /* continue: matches may overlap */
        }
    }
    free(pi);
    return count;
}

int main(void)
{
    const char *p = "ababaca";
    int pi[7];
    prefix_function(p, 7, pi);
    printf("pattern : a b a b a c a\npi      :");
    for (int i = 0; i < 7; i++) printf(" %d", pi[i]);
    printf("\n");
    int e[] = {0, 0, 1, 2, 3, 0, 1};
    for (int i = 0; i < 7; i++) assert(pi[i] == e[i]);

    int pos[32];
    int c = kmp_search("abababab", "abab", pos);
    printf("\"abab\" in \"abababab\" at:");
    for (int i = 0; i < c; i++) printf(" %d", pos[i]);
    printf("  (overlapping matches)\n");
    assert(c == 3 && pos[0] == 0 && pos[1] == 2 && pos[2] == 4);

    c = kmp_search("the cat sat on the mat", "at", pos);
    assert(c == 3);
    return 0;
}
