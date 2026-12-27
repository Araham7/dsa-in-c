/* Example 04: SEPARATE CHAINING wala hash map (int key -> int value).
 *
 * Har bucket ek linked list (Phase 6) ka head hai. Takraane wali keys ek bucket share karti hain.
 * Asli zindagi: lekhak ke surname ke pehle letter ke hisaab se library ki ek shelf -
 * "S" shelf par bahut kitaabein, tum sirf wahi shelf dekhte ho.
 *
 *   put(k, v): bucket h(k) mein dekho; mile to update, warna head par insert.
 *   get(k):    bucket h(k) scan karo.
 *   del(k):    Node ** walk se bucket h(k) se unlink karo.
 * Load factor alpha = n / m. Jab alpha > 1, hum m DUGNA karte hain aur har node dobara insert karte hain (rehash).
 * Average keemat O(1 + alpha). (key, value) jodiyon ke brute-force array se jaancha gaya.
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
        for (Node *p = h->b[i], *nx; p; p = nx) {     /* har node le jao; koi naya malloc nahi */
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
    if (++h->n > h->m) rehash(h);                    /* load factor <= 1 rakho */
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

    /* dheeme reference ke khilaaf random test: keys 0..499, array 'present' + 'value' */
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
