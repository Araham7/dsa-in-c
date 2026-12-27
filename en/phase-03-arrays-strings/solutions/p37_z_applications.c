/* Problem 37: Z-algorithm applications.
 *   (a) count occurrences of p in t
 *   (b) for every position i of s, the length of the longest prefix of s that starts
 *       at i (that IS the Z array) -> sum of Z values = total prefix matches
 *   (c) longest proper prefix of s that also appears somewhere else in s = max Z[i], i>0
 * Checked against brute force.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

void z_function(const char *s, int n, int *z)
{
    if (n == 0) return;
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        z[i] = (i < r) ? (r - i < z[i - l] ? r - i : z[i - l]) : 0;
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
}

int count_occurrences(const char *t, const char *p)
{
    int n = (int)strlen(t), m = (int)strlen(p), L = m + 1 + n, c = 0;
    if (m == 0) return 0;
    char *s = malloc(L + 1);
    int *z = malloc(L * sizeof *z);
    if (!s || !z) { free(s); free(z); return -1; }
    sprintf(s, "%s\1%s", p, t);
    z_function(s, L, z);
    for (int i = m + 1; i < L; i++) c += (z[i] >= m);
    free(s); free(z);
    return c;
}

int main(void)
{
    assert(count_occurrences("abababa", "aba") == 3);
    assert(count_occurrences("aaaa", "b") == 0);

    char s[61], p[5];
    int z[61];
    for (int t = 0; t < 500; t++) {
        int n = rnd_range(1, 60), m = rnd_range(1, 4);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 1));
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd_range(0, 1));
        s[n] = p[m] = '\0';
        int want = 0;
        for (int i = 0; i + m <= n; i++) want += !strncmp(s + i, p, m);
        assert(count_occurrences(s, p) == want);

        z_function(s, n, z);
        int best = 0;
        for (int i = 1; i < n; i++) {
            int len = 0;
            while (i + len < n && s[len] == s[i + len]) len++;     /* brute Z */
            assert(z[i] == len);
            if (len > best) best = len;
        }
        int mx = 0;
        for (int i = 1; i < n; i++) if (z[i] > mx) mx = z[i];
        assert(mx == best);
    }
    printf("p37 OK\n");
    return 0;
}
