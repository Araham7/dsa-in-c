/* Problem 01: Find all occurrences of a pattern in a text with KMP, and also count
 *             how many times EACH PREFIX of the pattern occurs in the text.
 * Part 2 trick: run the KMP automaton over the text; at every text position the
 * matched length j means prefix j ends here - and so do all its BORDERS
 * (pi[j-1], pi[pi[j-1]-1], ...). Count j directly, then push counts down the
 * border chain once at the end (longest prefixes first).  O(n + m).
 * Checked against brute force.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; i++) { while (k && p[i] != p[k]) k = pi[k - 1]; if (p[i] == p[k]) k++; pi[i] = k; }
}

/* matches[] = start positions; cnt[len] = occurrences of prefix of length len (1..m) */
int kmp(const char *t, const char *p, int *matches, long long *cnt)
{
    int n = (int)strlen(t), m = (int)strlen(p), k = 0;
    int *pi = malloc(m * sizeof(int));
    prefix_function(p, m, pi);
    for (int len = 0; len <= m; len++) cnt[len] = 0;
    for (int i = 0, j = 0; i < n; i++) {
        while (j && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) j++;
        cnt[j]++;                                      /* prefix j ends at i */
        if (j == m) { matches[k++] = i - m + 1; j = pi[j - 1]; }
    }
    for (int len = m; len >= 1; len--) if (pi[len - 1]) cnt[pi[len - 1]] += cnt[len];   /* borders also end there */
    free(pi);
    return k;
}

int main(void)
{
    char t[400], p[10];
    int mt[400];
    long long cnt[11];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 300), m = rnd(1, 8);
        for (int i = 0; i < n; i++) t[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd(0, 1));
        t[n] = p[m] = '\0';
        int k = kmp(t, p, mt, cnt), j = 0;
        for (int i = 0; i + m <= n; i++) if (!strncmp(t + i, p, m)) { assert(j < k && mt[j] == i); j++; }
        assert(j == k);
        for (int len = 1; len <= m; len++) {
            long long want = 0;
            for (int i = 0; i + len <= n; i++) want += !strncmp(t + i, p, len);
            assert(cnt[len] == want);
        }
    }
    printf("p01 OK\n");
    return 0;
}
