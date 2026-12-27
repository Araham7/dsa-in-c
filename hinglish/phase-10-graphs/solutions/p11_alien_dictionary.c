/* Problem 11: Ek alien bhasha chhote letters ek anjaan KRAM mein use karti hai. Us kram mein
 *             SORTED words ki list diye jaane par, ek sambhav letter kram dhoondho.
 *   ["wrt","wrf","er","ett","rftt"] -> "wertf"
 * Har PAAS ki jodi words compare karo: pehla alag letter ek edge deta hai
 * a -> b ("a, b se pehle aata hai"). Phir dikhne wale letters ko topological sort karo.
 * Invalid cases: cycle, ya word ke baad uska apna PREFIX ("abc" phir "ab").
 * Check: mile kram se words sort karne par di gayi list sorted rehni chahiye.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

/* kram ki lambai return karta hai (0 = invalid) */
int alien_order(char (*w)[12], int n, char *out)
{
    int adj[26][26] = {{0}}, indeg[26] = {0}, present[26] = {0}, k = 0;
    for (int i = 0; i < n; i++) for (const char *p = w[i]; *p; p++) present[*p - 'a'] = 1;
    for (int i = 0; i + 1 < n; i++) {
        const char *a = w[i], *b = w[i + 1];
        int j = 0;
        while (a[j] && a[j] == b[j]) j++;
        if (!a[j]) continue;                           /* a, b ka prefix hai: theek, koi jaankari nahi */
        if (!b[j]) return 0;                           /* b, a ka proper prefix hai: asambhav */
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
    for (int it = 0; it < 2000; it++) {                /* words banao, unhe gupt kram se sort karo, ek valid kram wapas pao */
        int secret[6] = {0, 1, 2, 3, 4, 5};
        for (int i = 5; i > 0; i--) { int j = rnd(0, i), t = secret[i]; secret[i] = secret[j]; secret[j] = t; }
        for (int c = 0; c < 26; c++) rank_of[c] = 99;
        for (int i = 0; i < 6; i++) rank_of[secret[i]] = i;
        int n = rnd(1, 40);
        for (int i = 0; i < n; i++) { int L = rnd(1, 5); for (int j = 0; j < L; j++) w[i][j] = (char)('a' + rnd(0, 5)); w[i][L] = '\0'; }
        for (int i = 1; i < n; i++) for (int j = i; j > 0 && alien_cmp(w[j - 1], w[j]) > 0; j--) { char t[12]; strcpy(t, w[j]); strcpy(w[j], w[j - 1]); strcpy(w[j - 1], t); }
        int k = alien_order(w, n, out);
        assert(k > 0);                                 /* ek valid kram maujood hai (gupt wala) */
        for (int c = 0; c < 26; c++) rank_of[c] = 99;
        for (int i = 0; i < k; i++) rank_of[out[i] - 'a'] = i;
        for (int i = 0; i + 1 < n; i++) assert(alien_cmp(w[i], w[i + 1]) <= 0);   /* mila kram bhi unhe sort karta hai */
    }
    printf("p11 OK\n");
    return 0;
}
