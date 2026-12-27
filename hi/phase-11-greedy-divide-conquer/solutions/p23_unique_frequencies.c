/* प्रश्न 23: न्यूनतम deletions ताकि कोई दो अलग अक्षरों की frequency समान न हो
 *             (पूरी तरह हटाए अक्षरों की frequency 0 है, जो दोहरा सकती है)।
 *   "aab" -> 0;  "aaabbbcc" -> 2;  "ceabaacb" -> 2
 * Greedy: frequencies DESCENDING sort करें; हर अगली frequency अधिकतम
 * (पिछली रखी frequency - 1) हो सकती है; अतिरिक्त delete करें (0 से नीचे कभी नहीं)।
 * सभी final frequency choices पर brute force से जाँचा (बहुत छोटे inputs)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int min_deletions(const char *s)
{
    int f[26] = {0};
    for (; *s; s++) f[*s - 'a']++;
    for (int i = 1; i < 26; i++) for (int j = i; j > 0 && f[j] > f[j - 1]; j--) { int t = f[j]; f[j] = f[j - 1]; f[j - 1] = t; }
    int del = 0, allowed = f[0];
    for (int i = 0; i < 26 && f[i]; i++) {
        if (f[i] > allowed) { del += f[i] - allowed; f[i] = allowed; }
        allowed = f[i] > 0 ? f[i] - 1 : 0;
    }
    return del;
}

static int best_del, F[4], K;
static void brute(int i, int used_mask, int del)       /* अक्षर i के लिए final frequency चुनें */
{
    if (del >= best_del) return;
    if (i == K) { best_del = del; return; }
    for (int v = F[i]; v >= 0; v--) if (v == 0 || !(used_mask >> v & 1)) brute(i + 1, v ? used_mask | 1 << v : used_mask, del + F[i] - v);
}

int main(void)
{
    assert(min_deletions("aab") == 0 && min_deletions("aaabbbcc") == 2 && min_deletions("ceabaacb") == 2);
    char s[40];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 25);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 3));
        s[n] = '\0';
        K = 4;
        for (int c = 0; c < 4; c++) { F[c] = 0; for (int i = 0; i < n; i++) F[c] += s[i] == 'a' + c; }
        best_del = 1 << 30;
        brute(0, 0, 0);
        assert(min_deletions(s) == best_del);
    }
    printf("p23 OK\n");
    return 0;
}
