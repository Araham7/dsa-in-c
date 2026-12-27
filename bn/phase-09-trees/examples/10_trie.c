/* উদাহরণ 10: ছোট হাতের শব্দের জন্য TRIE (prefix tree)।
 *
 * প্রতিটি node-এর 26টি child pointer (প্রতি অক্ষরে একটি) আর একটি flag "এখানে শব্দ শেষ"।
 * Root থেকে path শব্দটি বানান করে, তাই একই prefix-এর সব শব্দ
 * tree-এর একই ওপরের অংশ ভাগ করে।
 *        root
 *        /  \
 *       c    d
 *       |    |
 *       a    o
 *      / \   |
 *    [t]  r [g]         words: cat, car, card, dog    ([x] = end of word)
 *         |
 *        [r]... (car) -> d -> [card]
 * insert/search/starts_with-এর খরচ O(শব্দের দৈর্ঘ্য), যত শব্দই রাখা থাকুক।
 * বাস্তব জীবন: ফোন keyboard autocomplete, router IP prefix table, অভিধানের thumb index।
 *
 * দেখানো: insert, search, prefix-এর শব্দ গোনা, delete (ফাঁকা শাখা ছাঁটে),
 * আর autocomplete (prefix-এর সব শব্দ, DFS দিয়ে বর্ণানুক্রমে)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct Trie { struct Trie *ch[26]; int end; int pass; } Trie;   /* pass = পেরিয়ে যাওয়া শব্দ */

Trie *trie_new(void) { return calloc(1, sizeof(Trie)); }

void trie_insert(Trie *t, const char *w)
{
    t->pass++;
    for (; *w; w++) {
        int c = *w - 'a';
        if (!t->ch[c]) t->ch[c] = trie_new();
        t = t->ch[c];
        t->pass++;
    }
    t->end++;
}

static const Trie *walk(const Trie *t, const char *p)
{
    for (; *p && t; p++) t = t->ch[*p - 'a'];
    return t;
}
int trie_search(const Trie *t, const char *w) { const Trie *n = walk(t, w); return n && n->end > 0; }
int trie_count_prefix(const Trie *t, const char *p) { const Trie *n = walk(t, p); return n ? n->pass : 0; }

/* থাকলে w-এর একটি copy delete করো; যেসব node দিয়ে আর কেউ যায় না সেগুলো free করে */
int trie_delete(Trie *root, const char *w)
{
    if (!trie_search(root, w)) return 0;
    Trie *t = root;
    t->pass--;
    for (; *w; w++) {
        int c = *w - 'a';
        Trie *child = t->ch[c];
        if (--child->pass == 0) {                      /* এই শাখার বাকি অংশ শুধু w-এর */
            t->ch[c] = NULL;
            /* নিচের পুরো এখন-অব্যবহৃত chain free করো */
            Trie *p = child;
            for (const char *q = w + 1; ; q++) {
                Trie *next = *q ? p->ch[*q - 'a'] : NULL;
                free(p);
                if (!next) break;
                p = next;
            }
            return 1;
        }
        t = child;
    }
    t->end--;
    return 1;
}

static void collect(const Trie *t, char *buf, int depth, char out[][32], int *k)
{
    if (t->end) { buf[depth] = '\0'; strcpy(out[(*k)++], buf); }
    for (int c = 0; c < 26; c++) if (t->ch[c]) { buf[depth] = (char)('a' + c); collect(t->ch[c], buf, depth + 1, out, k); }
}
int autocomplete(const Trie *t, const char *prefix, char out[][32])
{
    const Trie *n = walk(t, prefix);
    int k = 0;
    if (!n) return 0;
    char buf[32];
    strcpy(buf, prefix);
    collect(n, buf, (int)strlen(prefix), out, &k);
    return k;
}

void trie_free(Trie *t) { if (!t) return; for (int c = 0; c < 26; c++) trie_free(t->ch[c]); free(t); }

int main(void)
{
    Trie *t = trie_new();
    const char *words[] = {"cat", "car", "card", "care", "dog", "do", "dove"};
    for (int i = 0; i < 7; i++) trie_insert(t, words[i]);
    assert(trie_search(t, "car") && !trie_search(t, "ca") && trie_search(t, "do"));
    assert(trie_count_prefix(t, "car") == 3 && trie_count_prefix(t, "d") == 3 && trie_count_prefix(t, "x") == 0);
    char out[16][32];
    int k = autocomplete(t, "ca", out);
    printf("autocomplete(\"ca\"):");
    for (int i = 0; i < k; i++) printf(" %s", out[i]);
    printf("\n");
    assert(k == 4 && !strcmp(out[0], "car") && !strcmp(out[1], "card") && !strcmp(out[2], "care") && !strcmp(out[3], "cat"));
    assert(trie_delete(t, "card") && !trie_search(t, "card") && trie_search(t, "car") && trie_search(t, "care"));
    assert(trie_delete(t, "dove") && trie_search(t, "do") && trie_count_prefix(t, "do") == 2);
    assert(!trie_delete(t, "zebra"));
    trie_free(t);
    printf("trie OK\n");
    return 0;
}
