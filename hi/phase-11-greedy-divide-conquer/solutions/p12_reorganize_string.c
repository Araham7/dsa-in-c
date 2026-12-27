/* प्रश्न 12: स्ट्रिंग को ऐसे rearrange करें कि कोई दो पास के अक्षर बराबर न हों
 *             (या बताएँ असंभव है)।
 *   "aab" -> "aba";   "aaab" -> असंभव
 * संभव  <=>  सबसे ज़्यादा आने वाला अक्षर अधिकतम ceil(n/2) बार आता है।
 * Greedy construction: अक्षरों को frequency से sort करें (सबसे ज़्यादा पहले) और
 * सम positions 0, 2, 4, ... भरें फिर विषम 1, 3, 5, ... सबसे ज़्यादा आने वाला
 * अक्षर, पहले सम slots पर रखा, कभी ख़ुद को नहीं छू सकता।
 * जाँचा: output बिना बराबर पड़ोसियों का permutation है, और
 * "असंभव" counting condition से मेल खाता है (और छोटे inputs पर brute force से)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int reorganize(const char *s, char *out)
{
    int n = (int)strlen(s), f[26] = {0}, order[26];
    for (int i = 0; i < n; i++) f[s[i] - 'a']++;
    for (int c = 0; c < 26; c++) order[c] = c;
    for (int i = 1; i < 26; i++) for (int j = i; j > 0 && f[order[j]] > f[order[j - 1]]; j--) { int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t; }
    if (f[order[0]] > (n + 1) / 2) return 0;
    int pos = 0;
    for (int k = 0; k < 26; k++) {
        int c = order[k];
        for (int t = 0; t < f[c]; t++) {
            if (pos >= n) pos = 1;                     /* evens भर गए: odds पर आगे बढ़ें */
            out[pos] = (char)('a' + c);
            pos += 2;
        }
    }
    out[n] = '\0';
    return 1;
}

static int found;
static void perm(char *s, int k, int n) { if (found) return; if (k == n) { found = 1; return; } for (int i = k; i < n; i++) { char t = s[k]; s[k] = s[i]; s[i] = t; if (k == 0 || s[k] != s[k - 1]) perm(s, k + 1, n); t = s[k]; s[k] = s[i]; s[i] = t; } }

int main(void)
{
    char out[64], s[64];
    assert(reorganize("aab", out) && !strcmp(out, "aba") && !reorganize("aaab", out));
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, it < 2000 ? 8 : 50);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 3));
        s[n] = '\0';
        int ok = reorganize(s, out);
        if (ok) {
            int a[26] = {0}, b[26] = {0};
            for (int i = 0; i < n; i++) { a[s[i] - 'a']++; b[out[i] - 'a']++; if (i) assert(out[i] != out[i - 1]); }
            assert(!memcmp(a, b, sizeof a));
        }
        if (n <= 8) { char c[64]; strcpy(c, s); found = 0; perm(c, 0, n); assert(ok == found); }
    }
    printf("p12 OK\n");
    return 0;
}
