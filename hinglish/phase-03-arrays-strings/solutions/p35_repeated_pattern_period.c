/* Problem 35: (a) Kya s ek substring dohraakar ban sakta hai?  "abab" -> haan ("ab" x2),
 *                 "aba" -> nahi, "abcabcabcabc" -> haan.
 *             (b) s ka sabse chhota period (aise sabse chhote block ki length, ya n).
 * Prefix function: s ke sabse lambe border ki length pi[n-1] hai. Sabse chhota
 * period p = n - pi[n-1] hai; s poora dohraav hai agar aur sirf agar pi[n-1] > 0 aur n % p == 0.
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
    return (n % p == 0) ? p : n;      /* agar p n ko nahi kaat-ta, to poora dohraav nahi */
}

int repeated(const char *s) { int n = (int)strlen(s); return n > 0 && smallest_period(s) < n; }

int main(void)
{
    assert(repeated("abab") && !repeated("aba") && repeated("abcabcabcabc") && !repeated("a"));
    assert(smallest_period("abcabcabcabc") == 3 && smallest_period("aaaa") == 1);
    char s[41];
    for (int t = 0; t < 3000; t++) {
        int n = rnd_range(1, 40);
        if (rnd_range(0, 1)) {                     /* kuch periodic strings banao */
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
