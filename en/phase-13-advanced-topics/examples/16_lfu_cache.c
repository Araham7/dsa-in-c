/* Example 16: LFU cache (least FREQUENTLY used) with O(1) get and put.
 *
 * On overflow, evict the key used the FEWEST times; ties -> the least RECENTLY used
 * among them. (LRU was Phase 6 / problem 37.)
 * O(1) design:
 *   - key -> node (here: a direct table, keys are small)
 *   - for each frequency f, a doubly linked list of nodes with that frequency,
 *     most recent at the head
 *   - min_freq = the smallest frequency present
 *   get/put moves a node from list f to list f+1; if list min_freq became empty,
 *   min_freq++. A NEW key always has frequency 1, so min_freq = 1 after insertion.
 * Real life: CDN and database caches that keep "popular" items (not just "recent").
 * Checked against a slow simulation that stores (freq, last_used) per key.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXKEY 64
#define MAXF 200100
typedef struct N { int key, val, freq; struct N *prev, *next; } N;
typedef struct { N *node[MAXKEY]; N *head[MAXF], *tail[MAXF]; int cap, size, min_freq; } LFU;

static void unlink_node(LFU *c, N *x)
{
    if (x->prev) x->prev->next = x->next; else c->head[x->freq] = x->next;
    if (x->next) x->next->prev = x->prev; else c->tail[x->freq] = x->prev;
}
static void push_front(LFU *c, N *x)
{
    x->prev = NULL; x->next = c->head[x->freq];
    if (c->head[x->freq]) c->head[x->freq]->prev = x; else c->tail[x->freq] = x;
    c->head[x->freq] = x;
}
static void touch(LFU *c, N *x)                        /* one more use */
{
    unlink_node(c, x);
    if (x->freq == c->min_freq && !c->head[x->freq]) c->min_freq++;
    x->freq++;
    push_front(c, x);
}
int lfu_get(LFU *c, int key) { N *x = c->node[key]; if (!x) return -1; touch(c, x); return x->val; }
void lfu_put(LFU *c, int key, int val)
{
    if (c->cap == 0) return;
    N *x = c->node[key];
    if (x) { x->val = val; touch(c, x); return; }
    if (c->size == c->cap) {                           /* evict the LRU node of the min frequency */
        N *v = c->tail[c->min_freq];
        unlink_node(c, v);
        c->node[v->key] = NULL;
        free(v);
        c->size--;
    }
    x = malloc(sizeof *x);
    x->key = key; x->val = val; x->freq = 1;
    push_front(c, x);
    c->node[key] = x;
    c->min_freq = 1;
    c->size++;
}
void lfu_free(LFU *c) { for (int k = 0; k < MAXKEY; k++) free(c->node[k]); }

int main(void)
{
    static LFU c;
    for (int it = 0; it < 50; it++) {
        memset(&c, 0, sizeof c);
        c.cap = rnd(0, 6);
        int present[MAXKEY] = {0}, val[MAXKEY], freq[MAXKEY], last[MAXKEY], size = 0;
        for (int t = 1; t <= 4000; t++) {
            int k = rnd(0, 9);
            if (rnd(0, 1)) {
                int want = present[k] ? val[k] : -1;
                if (present[k]) { freq[k]++; last[k] = t; }
                assert(lfu_get(&c, k) == want);
            } else {
                int v = rnd(0, 999);
                lfu_put(&c, k, v);
                if (!c.cap) continue;
                if (present[k]) { val[k] = v; freq[k]++; last[k] = t; continue; }
                if (size == c.cap) {                   /* reference eviction: min freq, then oldest */
                    int ev = -1;
                    for (int j = 0; j < 10; j++) if (present[j] && (ev < 0 || freq[j] < freq[ev] || (freq[j] == freq[ev] && last[j] < last[ev]))) ev = j;
                    present[ev] = 0; size--;
                }
                present[k] = 1; val[k] = v; freq[k] = 1; last[k] = t; size++;
            }
        }
        lfu_free(&c);
    }
    printf("LFU cache OK\n");
    return 0;
}
