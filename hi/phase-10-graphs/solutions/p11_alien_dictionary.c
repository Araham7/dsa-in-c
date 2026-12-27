/* प्रश्न 11: एक alien भाषा छोटे अक्षर एक अज्ञात क्रम में इस्तेमाल करती है। उस क्रम में
 *             SORTED शब्दों की list दिए जाने पर, एक संभव अक्षर क्रम खोजें।
 *   ["wrt","wrf","er","ett","rftt"] -> "wertf"
 * हर पास की जोड़ी शब्द compare करें: पहला अलग अक्षर एक edge देता है
 * a -> b ("a, b से पहले आता है")। फिर दिखने वाले अक्षरों को topological sort करें।
 * Invalid मामले: cycle, या शब्द के बाद उसका अपना PREFIX ("abc" फिर "ab")।
 * जाँच: मिले क्रम से शब्द sort करने पर दी गई list sorted रहनी चाहिए।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

/* क्रम की लंबाई लौटाता है (0 = invalid) */
int alien_order(char (*w)[12], int n, char *out)
{
    int adj[26][26] = {{0}}, indeg[26] = {0}, present[26] = {0}, k = 0;
    for (int i = 0; i < n; i++) for (const char *p = w[i]; *p; p++) present[*p - 'a'] = 1;
    for (int i = 0; i + 1 < n; i++) {
        const char *a = w[i], *b = w[i + 1];
        int j = 0;
        while (a[j] && a[j] == b[j]) j++;
        if (!a[j]) continue;                           /* a, b का prefix है: ठीक, कोई जानकारी नहीं */
        if (!b[j]) return 0;                           /* b, a का proper prefix है: असंभव */
        if (!adj[a[j] - 'a'][b[j] - 'a']) { adj[a[j] - 'a'][b[j] - 'a'] = 1; indeg[b[j] - 'a']++; }
    }
    int q[26], h = 0, t = 0, total = 0;
    for (int c = 0; c < 26; c++) if (present[c]) { total++; if (!indeg[c]) q[t++] = c; }
    while (h < t) {
        int u = q[h++];
        out[k++] = (char)('a' + u);
        for (int v = 0; v < 26; v++) if (adj[u][v] && --indeg[v] == 0) q[t++] = v;
    }
    out[k] = '\0';
    return k == total ? k : 0;
}

static int rank_of[26];
static int alien_cmp(const char *a, const char *b)
{
    for (; *a && *a == *b; a++, b++) ;
    if (!*a) return *b ? -1 : 0;
    if (!*b) return 1;
    return rank_of[*a - 'a'] - rank_of[*b - 'a'];
}

int main(void)
{
    char w1[][12] = {"wrt", "wrf", "er", "ett", "rftt"}, out[27];
    assert(alien_order(w1, 5, out) == 5 && !strcmp(out, "wertf"));
    char w2[][12] = {"z", "x", "z"}, w3[][12] = {"abc", "ab"};
    assert(!alien_order(w2, 3, out) && !alien_order(w3, 2, out));
    char w[40][12];
    for (int it = 0; it < 2000; it++) {                /* शब्द बनाएँ, उन्हें गुप्त क्रम से sort करें, एक valid क्रम वापस पाएँ */
        int secret[6] = {0, 1, 2, 3, 4, 5};
        for (int i = 5; i > 0; i--) { int j = rnd(0, i), t = secret[i]; secret[i] = secret[j]; secret[j] = t; }
        for (int c = 0; c < 26; c++) rank_of[c] = 99;
        for (int i = 0; i < 6; i++) rank_of[secret[i]] = i;
        int n = rnd(1, 40);
        for (int i = 0; i < n; i++) { int L = rnd(1, 5); for (int j = 0; j < L; j++) w[i][j] = (char)('a' + rnd(0, 5)); w[i][L] = '\0'; }
        for (int i = 1; i < n; i++) for (int j = i; j > 0 && alien_cmp(w[j - 1], w[j]) > 0; j--) { char t[12]; strcpy(t, w[j]); strcpy(w[j], w[j - 1]); strcpy(w[j - 1], t); }
        int k = alien_order(w, n, out);
        assert(k > 0);                                 /* एक valid क्रम मौजूद है (गुप्त वाला) */
        for (int c = 0; c < 26; c++) rank_of[c] = 99;
        for (int i = 0; i < k; i++) rank_of[out[i] - 'a'] = i;
        for (int i = 0; i + 1 < n; i++) assert(alien_cmp(w[i], w[i + 1]) <= 0);   /* मिला क्रम भी उन्हें sort करता है */
    }
    printf("p11 OK\n");
    return 0;
}
