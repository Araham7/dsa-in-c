/* Problem 31: Time-based key-value store.
 *   set(key, value, timestamp)      ek key ke timestamps badhte kram mein aate hain
 *   get(key, timestamp) -> SABSE BADE time <= timestamp par set value, ya na ho to ""
 * Map: key string -> (time, value) ka badhne wala array. Kyunki times badhte kram
 * mein aate hain array sorted hai, isliye get() ek BINARY SEARCH hai.
 * Asli zindagi: version history - "dopahar 3 baje config kya thi?".
 * Saare (key, time, value) triples ke linear scan se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int t; char v[16]; } TV;
typedef struct Key { char name[16]; TV *a; int n, cap; struct Key *next; } Key;
typedef struct { Key *b[256]; } TimeMap;

static uint32_t fnv(const char *s) { uint32_t h = 2166136261u; while (*s) { h ^= (unsigned char)*s++; h *= 16777619u; } return h; }

static Key *find_key(TimeMap *m, const char *name, int create)
{
    Key **head = &m->b[fnv(name) & 255];
    for (Key *k = *head; k; k = k->next) if (strcmp(k->name, name) == 0) return k;
    if (!create) return NULL;
    Key *k = calloc(1, sizeof *k);
    strcpy(k->name, name);
    k->next = *head; *head = k;
    return k;
}

void tm_set(TimeMap *m, const char *key, const char *val, int t)
{
    Key *k = find_key(m, key, 1);
    if (k->n == k->cap) { k->cap = k->cap ? 2 * k->cap : 4; k->a = realloc(k->a, k->cap * sizeof(TV)); }
    k->a[k->n].t = t;
    strcpy(k->a[k->n].v, val);
    k->n++;
}

const char *tm_get(TimeMap *m, const char *key, int t)
{
    Key *k = find_key(m, key, 0);
    if (!k) return "";
    int lo = 0, hi = k->n - 1, ans = -1;               /* time <= t wala aakhri index */
    while (lo <= hi) { int mid = lo + (hi - lo) / 2; if (k->a[mid].t <= t) { ans = mid; lo = mid + 1; } else hi = mid - 1; }
    return ans < 0 ? "" : k->a[ans].v;
}

void tm_free(TimeMap *m)
{
    for (int i = 0; i < 256; i++) for (Key *k = m->b[i], *nx; k; k = nx) { nx = k->next; free(k->a); free(k); }
}

int main(void)
{
    TimeMap m = {{0}};
    tm_set(&m, "foo", "bar", 1);
    assert(strcmp(tm_get(&m, "foo", 1), "bar") == 0 && strcmp(tm_get(&m, "foo", 3), "bar") == 0);
    tm_set(&m, "foo", "bar2", 4);
    assert(strcmp(tm_get(&m, "foo", 4), "bar2") == 0 && strcmp(tm_get(&m, "foo", 5), "bar2") == 0);
    assert(strcmp(tm_get(&m, "foo", 0), "") == 0 && strcmp(tm_get(&m, "baz", 9), "") == 0);
    tm_free(&m);

    TimeMap r = {{0}};
    static struct { char k[16], v[16]; int t; } log[20000];
    int nlog = 0, clock = 0;
    for (int it = 0; it < 20000; it++) {
        char key[16], val[16];
        snprintf(key, sizeof key, "k%d", rnd(0, 40));
        if (rnd(0, 1)) {
            clock += rnd(1, 3);
            snprintf(val, sizeof val, "v%d", rnd(0, 999));
            tm_set(&r, key, val, clock);
            strcpy(log[nlog].k, key); strcpy(log[nlog].v, val); log[nlog].t = clock; nlog++;
        } else {
            int t = rnd(0, clock + 2);
            const char *want = "";
            int best = -1;
            for (int i = 0; i < nlog; i++) if (strcmp(log[i].k, key) == 0 && log[i].t <= t && log[i].t > best) { best = log[i].t; want = log[i].v; }
            assert(strcmp(tm_get(&r, key, t), want) == 0);
        }
    }
    tm_free(&r);
    printf("p31 OK\n");
    return 0;
}
