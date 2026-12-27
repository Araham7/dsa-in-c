/* Problem 20: Remove duplicate letters so every letter appears ONCE, and the result
 *             is the lexicographically SMALLEST possible (it must be a subsequence).
 *   "bcabc" -> "abc";   "cbacdcbc" -> "acdb"
 * Greedy with a MONOTONIC STACK (Phase 7): for each char c (skip if already in
 * the stack): while the top is BIGGER than c AND the top appears again later,
 * pop it (we can take it later, and c first is smaller). Push c.
 * Checked against brute force over all subsequences that contain each letter once.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void smallest_unique(const char *s, char *out)
{
    int n = (int)strlen(s), last[26], top = 0;
    char in[26] = {0};
    for (int i = 0; i < n; i++) last[s[i] - 'a'] = i;
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        if (in[c]) continue;
        while (top && out[top - 1] > s[i] && last[out[top - 1] - 'a'] > i) in[out[--top] - 'a'] = 0;
        out[top++] = s[i];
        in[c] = 1;
    }
    out[top] = '\0';
}

int main(void)
{
    char out[32], s[32], best[32], t[32];
    smallest_unique("bcabc", out);    assert(!strcmp(out, "abc"));
    smallest_unique("cbacdcbc", out); assert(!strcmp(out, "acdb"));
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 13);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 4));
        s[n] = '\0';
        int need = 0;
        for (int c = 0; c < 5; c++) if (strchr(s, 'a' + c)) need |= 1 << c;
        best[0] = '\0';
        for (int mask = 0; mask < (1 << n); mask++) {
            int k = 0, have = 0, ok = 1;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { int c = s[i] - 'a'; if (have >> c & 1) ok = 0; have |= 1 << c; t[k++] = s[i]; }
            t[k] = '\0';
            if (ok && have == need && (!best[0] || strcmp(t, best) < 0)) strcpy(best, t);
        }
        smallest_unique(s, out);
        assert(!strcmp(out, best));
    }
    printf("p20 OK\n");
    return 0;
}
