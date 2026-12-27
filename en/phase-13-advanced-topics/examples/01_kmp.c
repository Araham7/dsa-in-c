/* Example 01: KMP (Knuth-Morris-Pratt) string search in O(n + m).
 *
 * The naive search restarts from scratch after a mismatch: O(n * m) in the worst
 * case ("aaaa...ab" in "aaaa...aaa"). KMP never moves backwards in the text.
 * PREFIX FUNCTION pi[i] = length of the longest proper prefix of p[0..i] that is
 * also a SUFFIX of p[0..i].   p = "ababaca" -> pi = 0 0 1 2 3 0 1
 * On a mismatch after matching j characters, the pattern can slide so that the
 * first pi[j-1] characters still match - they are both a prefix and what we just saw.
 * Real life: grep, text editors' "find", intrusion detection on network packets,
 * searching a UART byte stream for a sync header without buffering it.
 * We count character comparisons for naive vs KMP on a bad case.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

static long long cmps;

void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];   /* fall back to a shorter border */
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
}

int kmp_search(const char *t, const char *p, int *pos)   /* all occurrences */
{
    int n = (int)strlen(t), m = (int)strlen(p), cnt = 0;
    if (m == 0) return 0;
    int *pi = malloc(m * sizeof(int));
    prefix_function(p, m, pi);
    for (int i = 0, j = 0; i < n; i++) {
        while (j > 0 && (cmps++, t[i] != p[j])) j = pi[j - 1];
        if ((cmps++, t[i] == p[j])) j++;
        if (j == m) { pos[cnt++] = i - m + 1; j = pi[j - 1]; }   /* found; keep going for overlaps */
    }
    free(pi);
    return cnt;
}

int naive_search(const char *t, const char *p, int *pos)
{
    int n = (int)strlen(t), m = (int)strlen(p), cnt = 0;
    for (int i = 0; m && i + m <= n; i++) {
        int j = 0;
        while (j < m && (cmps++, t[i + j] == p[j])) j++;
        if (j == m) pos[cnt++] = i;
    }
    return cnt;
}

int main(void)
{
    int pi[8];
    prefix_function("ababaca", 7, pi);
    int want[] = {0, 0, 1, 2, 3, 0, 1};
    for (int i = 0; i < 7; i++) assert(pi[i] == want[i]);

    static char t[20001], p[1001];
    static int a[20001], b[20001];
    for (int i = 0; i < 20000; i++) t[i] = 'a';
    t[20000] = '\0';
    for (int i = 0; i < 999; i++) p[i] = 'a';
    p[999] = 'b'; p[1000] = '\0';
    cmps = 0; naive_search(t, p, a);
    long long naive_c = cmps;
    cmps = 0; kmp_search(t, p, b);
    printf("bad case (text 20000 a's, pattern a^999 b): naive %lld comparisons, KMP %lld\n", naive_c, cmps);

    char tt[300], pp[8];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 299), m = rnd(1, 7);
        for (int i = 0; i < n; i++) tt[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) pp[i] = (char)('a' + rnd(0, 1));
        tt[n] = pp[m] = '\0';
        int x = kmp_search(tt, pp, a), y = naive_search(tt, pp, b);
        assert(x == y);
        for (int i = 0; i < x; i++) assert(a[i] == b[i]);
    }
    printf("KMP OK\n");
    return 0;
}
