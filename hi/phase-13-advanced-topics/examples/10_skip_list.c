/* उदाहरण 10: SKIP LIST - "express lanes" वाली sorted linked list।
 *
 * Level 0 एक साधारण sorted linked list है। हर node probability 1/2 से level 1 तक
 * भी promote होता है, probability 1/4 से level 2 तक, ... Search top level से शुरू होता है
 * और जब भी अगला node आगे निकल जाए एक level नीचे उतरता है।
 * Expected O(log n) search/insert/delete - balanced BST जैसा, पर बिना rotations के,
 * बस pointers और coin flips। Concurrent बनाना आसान, इसलिए Redis
 * (sorted sets), LevelDB/RocksDB (memtables) और Java का ConcurrentSkipListMap इसे इस्तेमाल करते हैं।
 * असल ज़िंदगी: slow trains (हर station) और express trains (कुछ stations) वाली
 * metro line - express लें, फिर अपने stop के पास slow train में बदलें।
 * Random operations के बाद sorted reference ऐरे से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXLVL 20
typedef struct SNode { int key; struct SNode *next[MAXLVL]; } SNode;
typedef struct { SNode head; int level, n; } SkipList;

static int random_level(void) { int l = 1; while (l < MAXLVL && rnd(0, 1)) l++; return l; }

void sl_init(SkipList *s) { s->level = 1; s->n = 0; for (int i = 0; i < MAXLVL; i++) s->head.next[i] = NULL; }

int sl_contains(const SkipList *s, int key)
{
    const SNode *x = &s->head;
    for (int i = s->level - 1; i >= 0; i--) while (x->next[i] && x->next[i]->key < key) x = x->next[i];   /* express, फिर नीचे */
    x = x->next[0];
    return x && x->key == key;
}

int sl_insert(SkipList *s, int key)
{
    SNode *update[MAXLVL], *x = &s->head;              /* हर level पर 'key' से पहले का आख़िरी node */
    for (int i = s->level - 1; i >= 0; i--) { while (x->next[i] && x->next[i]->key < key) x = x->next[i]; update[i] = x; }
    if (x->next[0] && x->next[0]->key == key) return 0;
    int lvl = random_level();
    for (int i = s->level; i < lvl; i++) update[i] = &s->head;
    if (lvl > s->level) s->level = lvl;
    SNode *nd = malloc(sizeof *nd);
    nd->key = key;
    for (int i = 0; i < lvl; i++) { nd->next[i] = update[i]->next[i]; update[i]->next[i] = nd; }
    for (int i = lvl; i < MAXLVL; i++) nd->next[i] = NULL;
    s->n++;
    return 1;
}

int sl_erase(SkipList *s, int key)
{
    SNode *update[MAXLVL], *x = &s->head;
    for (int i = s->level - 1; i >= 0; i--) { while (x->next[i] && x->next[i]->key < key) x = x->next[i]; update[i] = x; }
    x = x->next[0];
    if (!x || x->key != key) return 0;
    for (int i = 0; i < s->level; i++) if (update[i]->next[i] == x) update[i]->next[i] = x->next[i];
    free(x);
    while (s->level > 1 && !s->head.next[s->level - 1]) s->level--;
    s->n--;
    return 1;
}

void sl_free(SkipList *s) { SNode *x = s->head.next[0]; while (x) { SNode *nx = x->next[0]; free(x); x = nx; } }

int main(void)
{
    SkipList s;
    sl_init(&s);
    static char present[5000];
    for (int it = 0; it < 100000; it++) {
        int k = rnd(0, 4999), op = rnd(0, 2);
        if (op == 0) { assert(sl_insert(&s, k) == !present[k]); present[k] = 1; }
        else if (op == 1) { assert(sl_erase(&s, k) == present[k]); present[k] = 0; }
        else assert(sl_contains(&s, k) == present[k]);
    }
    int prev = -1, cnt = 0;                            /* level 0 sorted और पूरा होना चाहिए */
    for (SNode *x = s.head.next[0]; x; x = x->next[0]) { assert(x->key > prev && present[x->key]); prev = x->key; cnt++; }
    assert(cnt == s.n);
    printf("skip list OK: %d keys, %d levels\n", s.n, s.level);
    sl_free(&s);
    return 0;
}
