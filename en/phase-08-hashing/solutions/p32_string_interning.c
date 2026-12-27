/* Problem 32: String INTERNING (a symbol table).
 *   intern("speed") -> 0, intern("temp") -> 1, intern("speed") -> 0 again
 *   name_of(1) -> "temp"
 * Each distinct string is stored ONCE and gets a small integer id. After that,
 * comparing two symbols is comparing two ints (no strcmp), and storing a symbol
 * costs 4 bytes. Compilers, interpreters and loggers do this.
 * Implementation: open addressing table of ids; the strings live in one growing
 * character arena ("pool"), and each id remembers its offset into the pool.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "rnd.h"

typedef struct {
    char *pool; size_t pool_len, pool_cap;   /* all strings, '\0'-separated */
    size_t *off; uint32_t *hash; int n, cap_ids;  /* per id: offset into pool, hash */
    int *slot; int cap;                      /* open addressing: id+1, 0 = empty */
} Interner;

static uint32_t fnv(const char *s) { uint32_t h = 2166136261u; while (*s) { h ^= (unsigned char)*s++; h *= 16777619u; } return h; }

void in_init(Interner *t) { memset(t, 0, sizeof *t); t->cap = 16; t->slot = calloc(t->cap, sizeof(int)); }

const char *name_of(const Interner *t, int id) { return t->pool + t->off[id]; }

static void grow_slots(Interner *t)
{
    int cap2 = t->cap * 2, *s2 = calloc(cap2, sizeof(int));
    for (int id = 0; id < t->n; id++) {
        uint32_t i = t->hash[id] & (cap2 - 1);
        while (s2[i]) i = (i + 1) & (cap2 - 1);
        s2[i] = id + 1;
    }
    free(t->slot); t->slot = s2; t->cap = cap2;
}

int intern(Interner *t, const char *s)
{
    uint32_t h = fnv(s), i = h & (t->cap - 1);
    for (; t->slot[i]; i = (i + 1) & (t->cap - 1)) {
        int id = t->slot[i] - 1;
        if (t->hash[id] == h && strcmp(name_of(t, id), s) == 0) return id;   /* hash first: cheap reject */
    }
    size_t len = strlen(s) + 1;                       /* new symbol: copy into the pool */
    if (t->pool_len + len > t->pool_cap) { t->pool_cap = (t->pool_cap + len) * 2; t->pool = realloc(t->pool, t->pool_cap); }
    memcpy(t->pool + t->pool_len, s, len);
    if (t->n == t->cap_ids) {
        t->cap_ids = t->cap_ids ? 2 * t->cap_ids : 8;
        t->off = realloc(t->off, t->cap_ids * sizeof(size_t));
        t->hash = realloc(t->hash, t->cap_ids * sizeof(uint32_t));
    }
    int id = t->n++;
    t->off[id] = t->pool_len; t->hash[id] = h; t->pool_len += len;
    t->slot[i] = id + 1;
    if (t->n * 2 > t->cap) grow_slots(t);
    return id;
}

void in_free(Interner *t) { free(t->pool); free(t->off); free(t->hash); free(t->slot); }

int main(void)
{
    Interner t;
    in_init(&t);
    assert(intern(&t, "speed") == 0 && intern(&t, "temp") == 1 && intern(&t, "speed") == 0);
    assert(strcmp(name_of(&t, 1), "temp") == 0);
    char words[3000][12];
    int ids[3000];
    for (int i = 0; i < 3000; i++) {                  /* many repeats from a small vocabulary */
        snprintf(words[i], 12, "w%d", rnd(0, 700));
        ids[i] = intern(&t, words[i]);
        assert(strcmp(name_of(&t, ids[i]), words[i]) == 0);
    }
    for (int i = 0; i < 3000; i += 7) for (int j = 0; j < 3000; j += 11)
        assert((ids[i] == ids[j]) == (strcmp(words[i], words[j]) == 0));   /* same id <=> same text */
    printf("p32 OK (%d distinct symbols, pool %zu bytes)\n", t.n, t.pool_len);
    in_free(&t);
    return 0;
}
