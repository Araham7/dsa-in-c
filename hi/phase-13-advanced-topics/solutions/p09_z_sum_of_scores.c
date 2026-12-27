/* प्रश्न 09: Z-function के दो उपयोग।
 *   (a) "sum of scores": हर suffix के लिए, पूरी string के साथ उसके longest common prefix की
 *       लंबाई, जोड़ी गई = z[i] का sum (z[0] = n के साथ)।
 *   (b) अलग substrings की संख्या, incrementally बनाई: जब अक्षर c
 *       s में जोड़ा जाता है, नए अलग substrings s+c के वे suffixes हैं जो
 *       पहले आ चुके सबसे लंबे से लंबे हैं - reverse(s+c) पर Z से मिले।
 *       कुल O(n^2), सरल और सटीक।
 * Brute force से जाँचा।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static void zf(const char *s, int n, int *z)
{
    if (!n) return;
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        z[i] = i < r ? (r - i < z[i - l] ? r - i : z[i - l]) : 0;
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
}

long long sum_of_scores(const char *s) { int n = (int)strlen(s), z[2000]; zf(s, n, z); long long t = 0; for (int i = 0; i < n; i++) t += z[i]; return t; }

long long distinct_incremental(const char *s)
{
    int n = (int)strlen(s), z[2000];
    char r[2000];
    long long total = 0;
    for (int len = 1; len <= n; len++) {               /* prefix s[0..len) */
        for (int i = 0; i < len; i++) r[i] = s[len - 1 - i];   /* उल्टा prefix */
        zf(r, len, z);
        int mx = 0;                                    /* prefix का सबसे लंबा suffix जो पहले दिखा */
        for (int i = 1; i < len; i++) if (z[i] > mx) mx = z[i];
        total += len - mx;                             /* mx से लंबे suffixes नए हैं */
    }
    return total;
}

int main(void)
{
    assert(sum_of_scores("babab") == 9 && sum_of_scores("azbazbzaz") == 14);
    char s[100], *subs[5000];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 60);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        long long want = 0;
        for (int i = 0; i < n; i++) { int k = 0; while (i + k < n && s[k] == s[i + k]) k++; want += k; }
        assert(sum_of_scores(s) == want);
        int k = 0;
        for (int i = 0; i < n; i++) for (int L = 1; i + L <= n; L++) { subs[k] = malloc(L + 1); memcpy(subs[k], s + i, L); subs[k][L] = '\0'; k++; }
        long long d = 0;
        for (int i = 0; i < k; i++) { int dup = 0; for (int j = 0; j < i && !dup; j++) dup = !strcmp(subs[i], subs[j]); d += !dup; }
        for (int i = 0; i < k; i++) free(subs[i]);
        assert(distinct_incremental(s) == d);
    }
    printf("p09 OK\n");
    return 0;
}
