/* प्रश्न 03: Word break। क्या s को dictionary words में तोड़ा जा सकता है? साथ ही: कितने
 *             splittings, और एक असली splitting।
 *   "leetcode", {leet, code} -> हाँ;  "catsanddog", {cat cats and sand dog} -> 2 तरीके
 * dp[i] = prefix s[0..i) को तोड़ने के तरीकों की संख्या
 *       = i पर ख़त्म होने वाले words w (s[i-|w|..i) == w) पर dp[i - |w|] का sum
 * एक splitting दोबारा बनाने के लिए आख़िरी इस्तेमाल हुआ word store करें।
 * Brute-force recursion से जाँचा गया।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

long long word_break(const char *s, char (*dict)[8], int nd, char *one)
{
    int n = (int)strlen(s), last[64];
    long long dp[64] = {0};
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        last[i] = -1;
        for (int k = 0; k < nd; k++) {
            int L = (int)strlen(dict[k]);
            if (L <= i && dp[i - L] && !strncmp(s + i - L, dict[k], L)) { dp[i] += dp[i - L]; last[i] = k; }
        }
    }
    one[0] = '\0';
    if (dp[n]) {                                       /* उल्टा दोबारा बनाएँ, फिर word क्रम पलटें */
        char parts[64][8]; int np = 0;
        for (int i = n; i > 0; i -= (int)strlen(dict[last[i]])) strcpy(parts[np++], dict[last[i]]);
        while (np) { strcat(one, parts[--np]); if (np) strcat(one, " "); }
    }
    return dp[n];
}

static long long brute(const char *s, char (*d)[8], int nd)
{
    if (!*s) return 1;
    long long r = 0;
    for (int k = 0; k < nd; k++) { int L = (int)strlen(d[k]); if (!strncmp(s, d[k], L)) r += brute(s + L, d, nd); }
    return r;
}

int main(void)
{
    char d1[][8] = {"cat", "cats", "and", "sand", "dog"}, one[200];
    assert(word_break("catsanddog", d1, 5, one) == 2);
    printf("catsanddog -> \"%s\"\n", one);
    char d[6][8], s[30];
    for (int it = 0; it < 5000; it++) {
        int nd = rnd(1, 5), n = rnd(0, 20);
        for (int k = 0; k < nd; k++) { int L = rnd(1, 3); for (int j = 0; j < L; j++) d[k][j] = (char)('a' + rnd(0, 1)); d[k][L] = '\0'; }
        int dup = 0;
        for (int a = 0; a < nd; a++) for (int b = a + 1; b < nd; b++) if (!strcmp(d[a], d[b])) dup = 1;
        if (dup) continue;                             /* दो बार लिखा word double-count करेगा */
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 1));
        s[n] = '\0';
        long long got = word_break(s, d, nd, one);
        assert(got == brute(s, d, nd));
        if (got) {                                     /* दोबारा बना split सच में s बनाता है */
            char joined[64] = "";
            for (char *p = one; *p; p++) if (*p != ' ') strncat(joined, p, 1);
            assert(!strcmp(joined, s));
        }
    }
    printf("p03 OK\n");
    return 0;
}
