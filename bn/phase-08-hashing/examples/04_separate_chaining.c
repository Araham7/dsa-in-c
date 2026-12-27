/* উদাহরণ 04: SEPARATE CHAINING-সহ hash map (int key -> int value)।
 *
 * প্রতিটি bucket একটি linked list (Phase 6)-এর head। সংঘর্ষী key একটি bucket ভাগ করে।
 * বাস্তব জীবন: লেখকের পদবির প্রথম অক্ষর অনুযায়ী লাইব্রেরির একটি তাক -
 * "S" তাকে অনেক বই, তুমি শুধু সেই তাক দেখো।
 *
 *   put(k, v): bucket h(k)-তে দেখো; পেলে update, নইলে head-এ insert।
 *   get(k):    bucket h(k) scan করো।
 *   del(k):    Node ** walk দিয়ে bucket h(k) থেকে unlink করো।
 * Load factor alpha = n / m। alpha > 1 হলে m দ্বিগুণ করি আর প্রতিটি node আবার insert করি (rehash)।
 * গড় খরচ O(1 + alpha)। (key, value) জোড়ার brute-force অ্যারে দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct Node { int key, val; struct Node *next; } Node;
typedef struct { Node **b; int m, n; } Map;

static uint32_t hash_int(uint32_t x) { x ^= x >> 16; x *= 0x45d9f3bu; x ^= x >> 16; return x; }

Map *map_new(int m) { Map *h = malloc(sizeof *h); h->m = m; h->n = 0; h->b = calloc(m, sizeof(Node *)); return h; }

static void rehash(Map *h)
{
    int newm = h->m * 2;
    Node **nb = calloc(newm, sizeof(Node *));
    for (int i = 0; i < h->m; i++)
        for (Node *p = h->b[i], *nx; p; p = nx) {     /* প্রতিটি node সরাও; নতুন malloc নেই */
            nx = p->next;
            uint32_t j = hash_int((uint32_t)p->key) % newm;
            p->next = nb[j]; nb[j] = p;
        }
    free(h->b);
    h->b = nb; h->m = newm;
}

void map_put(Map *h, int key, int val)
{
    uint32_t i = hash_int((uint32_t)key) % h->m;
    for (Node *p = h->b[i]; p; p = p->next) if (p->key == key) { p->val = val; return; }
    Node *nd = malloc(sizeof *nd);
    nd->key = key; nd->val = val; nd->next = h->b[i]; h->b[i] = nd;
    if (++h->n > h->m) rehash(h);                    /* load factor <= 1 রাখো */
}

int map_get(const Map *h, int key, int *val)
{
    for (Node *p = h->b[hash_int((uint32_t)key) % h->m]; p; p = p->next)
        if (p->key == key) { *val = p->val; return 1; }
    return 0;
}

int map_del(Map *h, int key)
{
    Node **link = &h->b[hash_int((uint32_t)key) % h->m];
    for (; *link; link = &(*link)->next)
        if ((*link)->key == key) { Node *d = *link; *link = d->next; free(d); h->n--; return 1; }
    return 0;
}

void map_free(Map *h)
{
    for (int i = 0; i < h->m; i++) for (Node *p = h->b[i], *nx; p; p = nx) { nx = p->next; free(p); }
    free(h->b); free(h);
}

int main(void)
{
    Map *h = map_new(4);
    map_put(h, 7, 70); map_put(h, 11, 110); map_put(h, 7, 77);
    int v;
    assert(map_get(h, 7, &v) && v == 77 && map_get(h, 11, &v) && v == 110 && !map_get(h, 3, &v));
    assert(map_del(h, 7) && !map_get(h, 7, &v) && !map_del(h, 7));
    map_free(h);

    /* ধীর reference-এর সাথে random পরীক্ষা: key 0..499, অ্যারে 'present' + 'value' */
    h = map_new(2);
    int present[500] = {0}, value[500];
    for (int t = 0; t < 100000; t++) {
        int k = rnd(0, 499), op = rnd(0, 2);
        if (op == 0) { int x = rnd(0, 1 << 20); map_put(h, k, x); present[k] = 1; value[k] = x; }
        else if (op == 1) assert(map_del(h, k) == present[k]), present[k] = 0;
        else { int got = map_get(h, k, &v); assert(got == present[k]); if (got) assert(v == value[k]); }
    }
    int cnt = 0; for (int i = 0; i < 500; i++) cnt += present[i];
    assert(cnt == h->n);
    printf("chaining map OK: n=%d buckets=%d load=%.2f\n", h->n, h->m, (double)h->n / h->m);
    map_free(h);
    return 0;
}
