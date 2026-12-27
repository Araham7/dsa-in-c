/* Problem 37: Text mein k sabse zyada aane wale words (barabari: alphabetical kram).
 *   "i love leetcode i love coding", k=2 -> "i", "love"
 * String map (chaining, words ki copies ka malik) -> entries ka array ->
 * (count desc, word asc) se sort -> pehle k.
 * Brute-force "linear search ke saath distinct words ki list" se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "rnd.h"

typedef struct E { char *w; int c; struct E *next; } E;
static uint32_t fnv(const char *s) { uint32_t h = 2166136261u; while (*s) { h ^= (unsigned char)*s++; h *= 16777619u; } return h; }
static int by_freq(const void *a, const void *b)
{
    const E *x = *(E *const *)a, *y = *(E *const *)b;
    return x->c != y->c ? y->c - x->c : strcmp(x->w, y->w);
}

/* top words out[] mein copy karta hai (har ek max 15 chars); kitne likhe return karta hai */
int top_k_words(const char *text, int k, char out[][16])
{
    enum { M = 1024 };
    E *b[M] = {0};
    int distinct = 0;
    char w[16];
    for (const char *p = text; *p; ) {
        while (*p == ' ') p++;
        if (!*p) break;
        int n = (int)strcspn(p, " ");
        memcpy(w, p, n); w[n] = '\0'; p += n;
        uint32_t h = fnv(w) % M;
        E *e = b[h];
        while (e && strcmp(e->w, w)) e = e->next;
        if (!e) { e = malloc(sizeof *e); e->w = malloc(n + 1); memcpy(e->w, w, n + 1); e->c = 0; e->next = b[h]; b[h] = e; distinct++; }
        e->c++;
    }
    E **all = malloc((distinct + 1) * sizeof *all);
    int j = 0;
    for (int i = 0; i < M; i++) for (E *e = b[i]; e; e = e->next) all[j++] = e;
    qsort(all, distinct, sizeof *all, by_freq);
    int got = k < distinct ? k : distinct;
    for (int i = 0; i < got; i++) strcpy(out[i], all[i]->w);
    free(all);
    for (int i = 0; i < M; i++) for (E *e = b[i], *nx; e; e = nx) { nx = e->next; free(e->w); free(e); }
    return got;
}

int main(void)
{
    char out[20][16];
    assert(top_k_words("i love leetcode i love coding", 2, out) == 2 && !strcmp(out[0], "i") && !strcmp(out[1], "love"));
    assert(top_k_words("the day is sunny the the the sunny is is", 4, out) == 4);
    assert(!strcmp(out[0], "the") && !strcmp(out[1], "is") && !strcmp(out[2], "sunny") && !strcmp(out[3], "day"));
    char text[4000];
    for (int t = 0; t < 200; t++) {
        int nw = rnd(0, 300), k = rnd(1, 10), len = 0;
        char words[300][8];
        for (int i = 0; i < nw; i++) { snprintf(words[i], 8, "w%c%c", 'a' + rnd(0, 3), 'a' + rnd(0, 3)); len += sprintf(text + len, "%s ", words[i]); }
        text[len] = '\0';
        char dw[300][8]; int dc[300], nd = 0;            /* brute force distinct + counts */
        for (int i = 0; i < nw; i++) {
            int j = 0;
            while (j < nd && strcmp(dw[j], words[i])) j++;
            if (j == nd) { strcpy(dw[nd], words[i]); dc[nd++] = 0; }
            dc[j]++;
        }
        int got = top_k_words(text, k, out);
        assert(got == (k < nd ? k : nd));
        for (int i = 0; i < got; i++) {                  /* out[i] (count desc, word asc) se i-th hona chahiye */
            int bi = -1;
            for (int j = 0; j < nd; j++) if (dc[j] >= 0 && (bi < 0 || dc[j] > dc[bi] || (dc[j] == dc[bi] && strcmp(dw[j], dw[bi]) < 0))) bi = j;
            assert(!strcmp(out[i], dw[bi]));
            dc[bi] = -1;
        }
    }
    printf("p37 OK\n");
    return 0;
}
