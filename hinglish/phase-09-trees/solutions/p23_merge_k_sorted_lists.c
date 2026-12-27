/* Problem 23: k sorted LINKED LISTS ko ek sorted list mein merge karo (koi naye nodes nahi).
 *   (a) k current heads ka min-heap: sabse chhota pop, jodo, uska next push.  O(N log k)
 *   (b) divide and conquer: lists ko jodiyon mein merge karo, round dar round.          O(N log k)
 * Heap (value, list index) ko ek long long mein pack karke rakhta hai:
 *   key = (value + OFFSET) * 1024 + list_index    (k <= 1024, values seemit)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct LN { int val; struct LN *next; } LN;
#define OFFSET 1000000LL

LN *merge_heap(LN **lists, int k)
{
    Heap h = {0};
    for (int i = 0; i < k; i++) if (lists[i]) heap_push(&h, (lists[i]->val + OFFSET) * 1024 + i);
    LN dummy = {0, NULL}, *tail = &dummy;
    while (h.n) {
        int i = (int)(heap_pop(&h) % 1024);
        LN *node = lists[i];
        lists[i] = node->next;                         /* us list ko aage badhao */
        tail->next = node; tail = node;
        if (lists[i]) heap_push(&h, (lists[i]->val + OFFSET) * 1024 + i);
    }
    tail->next = NULL;
    heap_free(&h);
    return dummy.next;
}

static LN *merge2(LN *a, LN *b)
{
    LN dummy = {0, NULL}, *t = &dummy;
    while (a && b) { if (a->val <= b->val) { t->next = a; a = a->next; } else { t->next = b; b = b->next; } t = t->next; }
    t->next = a ? a : b;
    return dummy.next;
}
LN *merge_dc(LN **lists, int k)
{
    if (k == 0) return NULL;
    for (int step = 1; step < k; step *= 2)            /* jodiyan merge karo: (0,1),(2,3).. phir (0,2),(4,6).. */
        for (int i = 0; i + step < k; i += 2 * step) lists[i] = merge2(lists[i], lists[i + step]);
    return lists[0];
}

static int cmp(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }

int main(void)
{
    static int all[60000];
    for (int it = 0; it < 100; it++) {
        int k = rnd(0, 50), total = 0;
        LN *l1[50], *l2[50];
        for (int i = 0; i < k; i++) l1[i] = l2[i] = NULL;  /* do same copies: har tareeke ke liye ek */
        for (int i = 0; i < k; i++) {
            int len = rnd(0, 40), v = rnd(-100, 100);
            LN **e1 = &l1[i], **e2 = &l2[i];
            for (int j = 0; j < len; j++) {
                v += rnd(0, 10);
                all[total++] = v;
                *e1 = malloc(sizeof(LN)); (*e1)->val = v; (*e1)->next = NULL; e1 = &(*e1)->next;
                *e2 = malloc(sizeof(LN)); (*e2)->val = v; (*e2)->next = NULL; e2 = &(*e2)->next;
            }
        }
        qsort(all, total, sizeof(int), cmp);
        LN *m1 = merge_heap(l1, k), *m2 = merge_dc(l2, k);
        int i = 0;
        for (LN *p = m1, *q = m2; p || q; i++) {
            assert(p && q && p->val == all[i] && q->val == all[i]);
            LN *pn = p->next, *qn = q->next;
            free(p); free(q);
            p = pn; q = qn;
        }
        assert(i == total);
    }
    printf("p23 OK\n");
    return 0;
}
