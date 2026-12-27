/* Problem 02: Shortest palindrome by adding characters ONLY IN FRONT of s.
 *   "aacecaaa" -> "aaacecaaa";   "abcd" -> "dcbabcd"
 * We need the longest palindromic PREFIX of s. Build  u = s + '#' + reverse(s).
 * pi[last] of u = the longest prefix of s that equals a suffix of reverse(s)
 *               = the longest palindromic prefix.  Then prepend the reverse of the rest.
 * O(n). Checked against brute force (try every prefix length).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void shortest_palindrome(const char *s, char *out)
{
    int n = (int)strlen(s), m = 2 * n + 1;
    char *u = malloc(m + 1);
    int *pi = malloc((m + 1) * sizeof(int));
    memcpy(u, s, n); u[n] = '#';
    for (int i = 0; i < n; i++) u[n + 1 + i] = s[n - 1 - i];
    u[m] = '\0';
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; i++) { while (k && u[i] != u[k]) k = pi[k - 1]; if (u[i] == u[k]) k++; pi[i] = k; }
    int L = pi[m - 1], o = 0;                          /* longest palindromic prefix */
    for (int i = n - 1; i >= L; i--) out[o++] = s[i];  /* reverse of the remaining suffix */
    memcpy(out + o, s, n + 1);
    free(u); free(pi);
}

static int ispal(const char *s, int n) { for (int i = 0; i < n / 2; i++) if (s[i] != s[n - 1 - i]) return 0; return 1; }

int main(void)
{
    char out[1000];
    shortest_palindrome("aacecaaa", out); assert(!strcmp(out, "aaacecaaa"));
    shortest_palindrome("abcd", out);     assert(!strcmp(out, "dcbabcd"));
    shortest_palindrome("", out);         assert(!strcmp(out, ""));
    char s[300], want[700];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 200);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 1));
        s[n] = '\0';
        int L = n;
        while (L > 0 && !ispal(s, L)) L--;
        int o = 0;
        for (int i = n - 1; i >= L; i--) want[o++] = s[i];
        memcpy(want + o, s, n + 1);
        shortest_palindrome(s, out);
        assert(!strcmp(out, want));
    }
    printf("p02 OK\n");
    return 0;
}
