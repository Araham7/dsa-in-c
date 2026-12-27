/* प्रश्न 36: LINKED LIST को O(n log n) समय में sort करें।
 *   (a) top-down merge sort: बीच में तोड़ें (slow/fast pointers), दोनों
 *       halves sort करें, merge करें।  O(log n) recursion depth।
 *   (b) BOTTOM-UP merge sort: size 1, 2, 4, ... के runs को relink करके in place merge करें।
 *       O(1) अतिरिक्त मेमोरी - बिल्कुल recursion नहीं (embedded के लिए अच्छा)।
 * Lists के लिए merge sort स्वाभाविक choice है: random access की ज़रूरत नहीं, और
 * merging copy करने की जगह nodes relink करता है। दोनों STABLE हैं।
 * Values के qsort से जाँचा, साथ में एक stability जाँच।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct L { int val, id; struct L *next; } L;

static L *merge(L *a, L *b)
{
    L d = {0, 0, NULL}, *t = &d;
    while (a && b) { if (a->val <= b->val) { t->next = a; a = a->next; } else { t->next = b; b = b->next; } t = t->next; }   /* <= इसे स्थिर (stable) रखता है */
    t->next = a ? a : b;
    return d.next;
}

L *sort_top_down(L *h)
{
    if (!h || !h->next) return h;
    L *slow = h, *fast = h->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    L *right = slow->next;
    slow->next = NULL;                                 /* दो में काटें */
    return merge(sort_top_down(h), sort_top_down(right));
}

static L *split(L *h, int k)                           /* k nodes के बाद काटें, बाकी लौटाएँ */
{
    for (int i = 1; h && i < k; i++) h = h->next;
    if (!h) return NULL;
    L *rest = h->next;
    h->next = NULL;
    return rest;
}
L *sort_bottom_up(L *h)
{
    int n = 0;
    for (L *p = h; p; p = p->next) n++;
    L dummy = {0, 0, h};
    for (int size = 1; size < n; size *= 2) {
        L *tail = &dummy, *cur = dummy.next;
        while (cur) {
            L *a = cur, *b = split(a, size);
            cur = split(b, size);
            tail->next = merge(a, b);
            while (tail->next) tail = tail->next;      /* merged run के end पर जाएँ */
        }
    }
    return dummy.next;
}

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main(void)
{
    static L nodes[2][3000];
    int vals[3000];
    for (int it = 0; it < 300; it++) {
        int n = rnd(0, 3000);
        for (int i = 0; i < n; i++) { vals[i] = rnd(0, 50); for (int v = 0; v < 2; v++) { nodes[v][i].val = vals[i]; nodes[v][i].id = i; nodes[v][i].next = i + 1 < n ? &nodes[v][i + 1] : NULL; } }
        qsort(vals, n, sizeof(int), cmp);
        L *r[2] = {sort_top_down(n ? &nodes[0][0] : NULL), sort_bottom_up(n ? &nodes[1][0] : NULL)};
        for (int v = 0; v < 2; v++) {
            int i = 0;
            for (L *p = r[v]; p; p = p->next, i++) {
                assert(p->val == vals[i]);
                if (p->next && p->next->val == p->val) assert(p->id < p->next->id);   /* stable */
            }
            assert(i == n);
        }
    }
    printf("p36 OK\n");
    return 0;
}
