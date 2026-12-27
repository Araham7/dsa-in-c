/* Problem 19: Minimum window substring: s ka sabse chhota substring jismein
 *             t ka har character ho (multiplicity ke saath). Na ho to "".
 *   s = "ADOBECODEBANC", t = "ABC" -> "BANC"
 * need[c] = c ke kitne abhi gayab hain; 'missing' = kul abhi gayab.
 * Right badhao; jab missing == 0, left ko tab tak sikodo jab tak valid rahe; darj karo.
 * O(|s| + |t|). Barabari: sabse left wali sabse chhoti window.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void min_window(const char *s, const char *t, char *out)
{
    int need[256] = {0}, missing = 0;
    for (; *t; t++) { need[(unsigned char)*t]++; missing++; }
    int n = (int)strlen(s), left = 0, best_l = 0, best_len = n + 1;
    for (int r = 0; r < n; r++) {
        if (need[(unsigned char)s[r]]-- > 0) missing--;           /* ek character jiski abhi bhi zaroorat thi */
        while (missing == 0) {
            if (r - left + 1 < best_len) { best_len = r - left + 1; best_l = left; }
            if (++need[(unsigned char)s[left]] > 0) missing++;    /* zaroori char hatana ise tod deta hai */
            left++;
        }
    }
    if (best_len > n) { out[0] = '\0'; return; }
    memcpy(out, s + best_l, best_len);
    out[best_len] = '\0';
}

static int covers(const char *s, int l, int r, const char *t)
{
    int c[256] = {0};
    for (int i = l; i <= r; i++) c[(unsigned char)s[i]]++;
    for (; *t; t++) if (--c[(unsigned char)*t] < 0) return 0;
    return 1;
}

int main(void)
{
    char out[200];
    min_window("ADOBECODEBANC", "ABC", out); assert(strcmp(out, "BANC") == 0);
    min_window("a", "aa", out);              assert(strcmp(out, "") == 0);
    min_window("aa", "aa", out);             assert(strcmp(out, "aa") == 0);
    char s[120], t[6], want[120];
    for (int k = 0; k < 2000; k++) {
        int n = rnd(0, 100), m = rnd(1, 4);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 3));
        s[n] = '\0';
        for (int i = 0; i < m; i++) t[i] = (char)('a' + rnd(0, 3));
        t[m] = '\0';
        want[0] = '\0';
        int bl = 0, blen = n + 1;
        for (int l = 0; l < n; l++) for (int r = l; r < n && r - l + 1 < blen; r++) if (covers(s, l, r, t)) { blen = r - l + 1; bl = l; break; }
        if (blen <= n) { memcpy(want, s + bl, blen); want[blen] = '\0'; }
        min_window(s, t, out);
        assert(strcmp(out, want) == 0);
    }
    printf("p19 OK\n");
    return 0;
}
