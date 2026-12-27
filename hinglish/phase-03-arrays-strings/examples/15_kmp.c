/*
 * 15_kmp.c
 * --------
 * Topic : O(n + m) mein Knuth-Morris-Pratt (KMP) pattern matching.
 *
 * Seedha matcher mismatch ke baad shuru se dobara chalta hai: worst case O(n*m)
 * (text "aaaa...ab", pattern "aaab"). KMP text mein kabhi peeche nahi jaata.
 *
 * PREFIX FUNCTION (failure function):
 *   pi[i] = p[0..i] ka sabse lamba PROPER prefix jo p[0..i] ka
 *           suffix bhi hai, uski length.
 *
 *   p   =  a  b  a  b  a  c  a
 *   pi  =  0  0  1  2  3  0  1
 *   jaise p[0..4] = "ababa": prefix "aba" == suffix "aba" -> pi[4] = 3
 *
 * j characters match karne ke baad mismatch par, hum jaante hain text
 * p[0..j-1] par khatam hota hai, isliye aise aage badh sakte hain jaise pi[j-1] characters match hue hon -
 * text dobara padhne ki zaroorat nahi.
 *
 * Trick: prefix function ko  pattern + '#' + text  par chalane se har woh
 * position milti hai jahan pi == m: wahi matches hain.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    int k = 0;                                /* current matched prefix ki length */
    for (int i = 1; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];   /* peeche hato */
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
}

/* t mein p ki saari ghatnaayein print aur count karta hai */
int kmp_search(const char *t, const char *p, int *positions)
{
    int n = (int)strlen(t), m = (int)strlen(p), count = 0;
    if (m == 0) return 0;
    int *pi = malloc(m * sizeof *pi);
    if (!pi) return -1;
    prefix_function(p, m, pi);
    int j = 0;                                /* ab tak match hue p ke characters */
    for (int i = 0; i < n; i++) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];   /* mismatch: pattern khiskao */
        if (t[i] == p[j]) j++;
        if (j == m) {                         /* i par khatam poora match */
            positions[count++] = i - m + 1;
            j = pi[j - 1];                    /* jaari rakho: matches overlap kar sakte hain */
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
