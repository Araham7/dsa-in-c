/* Problem 31: Replace every word in a sentence by its SHORTEST root from a
 *             dictionary (a root is a prefix of the word).
 *   roots: cat bat rat   "the cattle was rattled by the battery"
 *                     -> "the cat was rat by the bat"
 * Trie of roots; for each word walk down and stop at the FIRST end-of-word mark.
 * O(total length).  Checked against trying every root with strncmp.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

typedef struct T { struct T *ch[26]; int end; } T;
static void tins(T *t, const char *w) { for (; *w; w++) { int c = *w - 'a'; if (!t->ch[c]) t->ch[c] = calloc(1, sizeof(T)); t = t->ch[c]; } t->end = 1; }
static void tfree(T *t) { if (!t) return; for (int c = 0; c < 26; c++) tfree(t->ch[c]); free(t); }

void replace_words(const T *roots, const char *sentence, char *out)
{
    out[0] = '\0';
    for (const char *p = sentence; *p; ) {
        int n = (int)strcspn(p, " "), keep = n;
        const T *t = roots;
        for (int i = 0; i < n && t; i++) {
            t = t->ch[p[i] - 'a'];
            if (t && t->end) { keep = i + 1; break; }  /* shortest root found */
        }
        if (out[0]) strcat(out, " ");
        strncat(out, p, keep);
        p += n;
        while (*p == ' ') p++;
    }
}

int main(void)
{
    T *t = calloc(1, sizeof(T));
    tins(t, "cat"); tins(t, "bat"); tins(t, "rat");
    char out[256];
    replace_words(t, "the cattle was rattled by the battery", out);
    assert(strcmp(out, "the cat was rat by the bat") == 0);
    tfree(t);
    char roots[20][6], s[600], want[600], w[8];
    for (int it = 0; it < 500; it++) {
        t = calloc(1, sizeof(T));
        int nr = rnd(0, 20);
        for (int i = 0; i < nr; i++) { int L = rnd(1, 3); for (int j = 0; j < L; j++) roots[i][j] = (char)('a' + rnd(0, 2)); roots[i][L] = '\0'; tins(t, roots[i]); }
        int nw = rnd(1, 30);
        s[0] = want[0] = '\0';
        for (int k = 0; k < nw; k++) {
            int L = rnd(1, 6);
            for (int j = 0; j < L; j++) w[j] = (char)('a' + rnd(0, 2));
            w[L] = '\0';
            int best = L;
            for (int i = 0; i < nr; i++) { int rl = (int)strlen(roots[i]); if (rl < best && strncmp(w, roots[i], rl) == 0) best = rl; }
            if (k) { strcat(s, " "); strcat(want, " "); }
            strcat(s, w);
            strncat(want, w, best);
        }
        replace_words(t, s, out);
        assert(strcmp(out, want) == 0);
        tfree(t);
    }
    printf("p31 OK\n");
    return 0;
}
