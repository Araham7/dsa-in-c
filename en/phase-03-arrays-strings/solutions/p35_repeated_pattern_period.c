/* Problem 35: (a) Can s be built by repeating a substring?  "abab" -> yes ("ab" x2),
 *                 "aba" -> no, "abcabcabcabc" -> yes.
 *             (b) Smallest period of s (length of the shortest such block, or n).
 * Prefix function: the longest border of s has length pi[n-1]. The smallest
 * period is p = n - pi[n-1]; s is a full repetition iff pi[n-1] > 0 and n % p == 0.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

int smallest_period(const char *s)
{
    int n = (int)strlen(s);
    if (n == 0) return 0;
    int *pi = malloc(n * sizeof *pi);
    if (!pi) return -1;
    pi[0] = 0;
    for (int i = 1, k = 0; i < n; i++) {
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    int p = n - pi[n - 1];
    free(pi);
    return (n % p == 0) ? p : n;      /* if p doesn't divide n, no full repetition */
}

int repeated(const char *s) { int n = (int)strlen(s); return n > 0 && smallest_period(s) < n; }

int main(void)
{
    assert(repeated("abab") && !repeated("aba") && repeated("abcabcabcabc") && !repeated("a"));
    assert(smallest_period("abcabcabcabc") == 3 && smallest_period("aaaa") == 1);
    char s[41];
    for (int t = 0; t < 3000; t++) {
        int n = rnd_range(1, 40);
        if (rnd_range(0, 1)) {                     /* make some periodic strings */
            int p = rnd_range(1, n);
            for (int i = 0; i < p; i++) s[i] = (char)('a' + rnd_range(0, 1));
            for (int i = p; i < n; i++) s[i] = s[i - p];
        } else for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 1));
        s[n] = '\0';
        int want = n;
        for (int p = 1; p < n; p++) {
            if (n % p) continue;
            int ok = 1;
            for (int i = p; i < n; i++) if (s[i] != s[i - p]) { ok = 0; break; }
            if (ok) { want = p; break; }
        }
        assert(smallest_period(s) == want);
    }
    printf("p35 OK\n");
    return 0;
}
