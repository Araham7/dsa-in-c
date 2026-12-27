/* সমস্যা 10: নিম্নমুখী path গোনো (যেকোনো জায়গা থেকে শুরু, তার নিচে যেকোনো জায়গায় শেষ,
 *             শুধু parent -> child দিকে) যার যোগফল k।
 * Root-to-current path একটি অ্যারের মতো, তাই PREFIX SUM + COUNT MAP ব্যবহার করো
 * (Phase 8): এখানে শেষ যোগফল k-এর path = (আগের যেসব prefix
 * current_prefix - k-এর সমান তাদের সংখ্যা)। নিচে যাওয়ার আগে বর্তমান prefix map-এ যোগ করো,
 * ফেরার সময় সরাও (backtracking: sibling-রা যেন না দেখে)।
 * গড় O(n) বনাম "প্রতিটি node-এ নতুন যোগফল শুরু" -এর O(n * height)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

/* ছোট open-addressing count map: prefix sum -> count (key ঋণাত্মক হতে পারে) */
typedef struct { long long *key; int *cnt; unsigned char *used; int cap; } CMap;
static unsigned long long mix(unsigned long long z) { z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); }
static int *slot(CMap *m, long long k)
{
    unsigned long long i = mix((unsigned long long)k) & (m->cap - 1);
    while (m->used[i] && m->key[i] != k) i = (i + 1) & (m->cap - 1);
    if (!m->used[i]) { m->used[i] = 1; m->key[i] = k; m->cnt[i] = 0; }   /* entry কখনো সরে না; গণনা 0-তে নামতে পারে */
    return &m->cnt[i];
}

static long long dfs(const Node *t, long long prefix, long long k, CMap *m)
{
    if (!t) return 0;
    prefix += t->val;
    long long here = *slot(m, prefix - k);             /* t-তে শেষ path */
    (*slot(m, prefix))++;
    here += dfs(t->left, prefix, k, m) + dfs(t->right, prefix, k, m);
    (*slot(m, prefix))--;                              /* backtrack */
    return here;
}

long long count_paths(const Node *t, long long k)
{
    int n = tree_size(t);
    CMap m;
    m.cap = 16;
    while (m.cap < 4 * (n + 1)) m.cap *= 2;
    m.key = malloc(m.cap * sizeof(long long)); m.cnt = malloc(m.cap * sizeof(int)); m.used = calloc(m.cap, 1);
    (*slot(&m, 0))++;                                  /* ফাঁকা prefix */
    long long r = dfs(t, 0, k, &m);
    free(m.key); free(m.cnt); free(m.used);
    return r;
}

static long long from(const Node *t, long long need) { if (!t) return 0; need -= t->val; return (need == 0) + from(t->left, need) + from(t->right, need); }
static long long brute(const Node *t, long long k) { if (!t) return 0; return from(t, k) + brute(t->left, k) + brute(t->right, k); }

int main(void)
{
    int a[] = {10, 5, -3, 3, 2, NIL, 11, 3, -2, NIL, 1};
    Node *t = tree_from_level(a, 11);
    assert(count_paths(t, 8) == 3);
    tree_free(t);
    for (int it = 0; it < 500; it++) {
        Node *r = random_tree(rnd(0, 200), -3, 3);
        long long k = rnd(-4, 4);
        assert(count_paths(r, k) == brute(r, k));
        tree_free(r);
    }
    printf("p10 OK\n");
    return 0;
}
