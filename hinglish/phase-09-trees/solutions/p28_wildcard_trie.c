/* Problem 28: WILDCARD search wala word dictionary: add_word(w), search(p) jahan
 *             p mein '.' kisi bhi ek letter se match karta hai.
 *   add bad, dad, mad:  search("pad") nahi, "bad" haan, ".ad" haan, "b.." haan
 * Trie + DFS: normal letter ek child follow karta hai; '.' SAARE children try karta hai.
 * Har rakhe word ko seedhe match karke jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

typedef struct T { struct T *ch[26]; int end; } T;

void add_word(T *t, const char *w)
{
    for (; *w; w++) { int c = *w - 'a'; if (!t->ch[c]) t->ch[c] = calloc(1, sizeof(T)); t = t->ch[c]; }
    t->end = 1;
}
int search(const T *t, const char *p)
{
    if (!t) return 0;
    if (!*p) return t->end;
    if (*p == '.') {
        for (int c = 0; c < 26; c++) if (search(t->ch[c], p + 1)) return 1;
        return 0;
    }
    return search(t->ch[*p - 'a'], p + 1);
}
void tfree(T *t) { if (!t) return; for (int c = 0; c < 26; c++) tfree(t->ch[c]); free(t); }

static int matches(const char *w, const char *p) { if (strlen(w) != strlen(p)) return 0; for (; *p; p++, w++) if (*p != '.' && *p != *w) return 0; return 1; }

int main(void)
{
    T *t = calloc(1, sizeof(T));
    add_word(t, "bad"); add_word(t, "dad"); add_word(t, "mad");
    assert(!search(t, "pad") && search(t, "bad") && search(t, ".ad") && search(t, "b..") && !search(t, "b.") && !search(t, "...."));
    tfree(t);
    char words[300][8], p[8];
    for (int it = 0; it < 100; it++) {
        t = calloc(1, sizeof(T));
        int n = rnd(0, 300);
        for (int i = 0; i < n; i++) { int L = rnd(1, 5); for (int j = 0; j < L; j++) words[i][j] = (char)('a' + rnd(0, 3)); words[i][L] = '\0'; add_word(t, words[i]); }
        for (int q = 0; q < 200; q++) {
            int L = rnd(1, 6);
            for (int j = 0; j < L; j++) p[j] = rnd(0, 2) ? (char)('a' + rnd(0, 3)) : '.';
            p[L] = '\0';
            int want = 0;
            for (int i = 0; i < n && !want; i++) want = matches(words[i], p);
            assert(search(t, p) == want);
        }
        tfree(t);
    }
    printf("p28 OK\n");
    return 0;
}
