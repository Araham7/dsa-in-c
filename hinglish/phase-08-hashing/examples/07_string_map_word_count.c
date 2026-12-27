/* Example 07: Text mein WORDS GINNE ke liye String -> int map (chaining, FNV-1a).
 *
 * Keys strings hain, isliye map ko har key ki APNI copy rakhni chahiye (malloc + strcpy):
 * caller ka buffer agle word ke liye dobara use hoga.
 * Asli zindagi: election counting booth par tally sheet - har candidate ke naam ki
 * ek line, har baar naam aane par ek lakeer jodo.
 *
 * Ginne ke baad hum entries ko ek array mein copy karke count (ghatte) se sort karte hain,
 * phir word se, top words print karne ke liye.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include <assert.h>

typedef struct Entry { char *word; int count; struct Entry *next; } Entry;
typedef struct { Entry **b; int m, n; } WordMap;

static uint32_t fnv1a(const char *s) { uint32_t h = 2166136261u; while (*s) { h ^= (unsigned char)*s++; h *= 16777619u; } return h; }

static char *dupstr(const char *s) { size_t n = strlen(s) + 1; char *d = malloc(n); memcpy(d, s, n); return d; }   /* strdup C11 mein nahi hai */

WordMap *wm_new(void) { WordMap *w = malloc(sizeof *w); w->m = 16; w->n = 0; w->b = calloc(w->m, sizeof(Entry *)); return w; }

static void wm_grow(WordMap *w)
{
    int m2 = w->m * 2;
    Entry **nb = calloc(m2, sizeof(Entry *));
    for (int i = 0; i < w->m; i++)
        for (Entry *e = w->b[i], *nx; e; e = nx) { nx = e->next; uint32_t j = fnv1a(e->word) % m2; e->next = nb[j]; nb[j] = e; }
    free(w->b); w->b = nb; w->m = m2;
}

/* word ki count mein 1 jodo, naya ho to insert karo; nayi count return karta hai */
int wm_add(WordMap *w, const char *word)
{
    uint32_t i = fnv1a(word) % w->m;
    for (Entry *e = w->b[i]; e; e = e->next) if (strcmp(e->word, word) == 0) return ++e->count;
    Entry *e = malloc(sizeof *e);
    e->word = dupstr(word);                         /* key ki MALIK bano */
    e->count = 1; e->next = w->b[i]; w->b[i] = e;
    if (++w->n > w->m) wm_grow(w);
    return 1;
}

int wm_get(const WordMap *w, const char *word)
{
    for (Entry *e = w->b[fnv1a(word) % w->m]; e; e = e->next) if (strcmp(e->word, word) == 0) return e->count;
    return 0;
}

void wm_free(WordMap *w)
{
    for (int i = 0; i < w->m; i++) for (Entry *e = w->b[i], *nx; e; e = nx) { nx = e->next; free(e->word); free(e); }
    free(w->b); free(w);
}

static int by_count(const void *a, const void *b)
{
    const Entry *x = *(Entry *const *)a, *y = *(Entry *const *)b;
    if (x->count != y->count) return y->count - x->count;
    return strcmp(x->word, y->word);
}

int main(void)
{
    const char *text =
        "The quick brown fox jumps over the lazy dog. The dog sleeps; the fox runs! "
        "A fox, a dog and THE cat. Quick quick QUICK.";
    WordMap *w = wm_new();
    char word[64]; int len = 0;
    for (const char *p = text; ; p++) {             /* non-letters par todo, sab kuch lower-case karo */
        if (isalpha((unsigned char)*p)) { if (len < 63) word[len++] = (char)tolower((unsigned char)*p); }
        else { if (len) { word[len] = '\0'; wm_add(w, word); len = 0; } if (!*p) break; }
    }
    assert(wm_get(w, "the") == 5 && wm_get(w, "quick") == 4 && wm_get(w, "fox") == 3 && wm_get(w, "zebra") == 0);

    Entry **all = malloc(w->n * sizeof *all); int k = 0;
    for (int i = 0; i < w->m; i++) for (Entry *e = w->b[i]; e; e = e->next) all[k++] = e;
    qsort(all, k, sizeof *all, by_count);
    printf("%d distinct words. Top 5:\n", k);
    for (int i = 0; i < 5 && i < k; i++) printf("  %-6s %d\n", all[i]->word, all[i]->count);
    free(all);
    wm_free(w);
    return 0;
}
