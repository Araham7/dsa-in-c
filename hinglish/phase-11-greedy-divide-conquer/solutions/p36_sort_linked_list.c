/* Problem 36: LINKED LIST ko O(n log n) time mein sort karo.
 *   (a) top-down merge sort: beech mein todo (slow/fast pointers), dono
 *       halves sort karo, merge karo.  O(log n) recursion depth.
 *   (b) BOTTOM-UP merge sort: size 1, 2, 4, ... ke runs ko relink karke in place merge karo.
 *       O(1) extra memory - bilkul recursion nahi (embedded ke liye achha).
 * Lists ke liye merge sort swabhavik choice hai: random access ki zaroorat nahi, aur
 * merging copy karne ki jagah nodes relink karta hai. Dono STABLE hain.
 * Values ke qsort se jaancha, plus ek stability check.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct L { int val, id; struct L *next; } L;

static L *merge(L *a, L *b)
{
    L d = {0, 0, NULL}, *t = &d;
    while (a && b) { if (a->val <= b->val) { t->next = a; a = a->next; } else { t->next = b; b = b->next; } t = t->next; }   /* <= ise stable rakhta hai */
    t->next = a ? a : b;
    return d.next;
}

L *sort_top_down(L *h)
{
    if (!h || !h->next) return h;
    L *slow = h, *fast = h->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    L *right = slow->next;
    slow->next = NULL;                                 /* do mein kaato */
    return merge(sort_top_down(h), sort_top_down(right));
}

static L *split(L *h, int k)                           /* k nodes ke baad kaato, baaki return karo */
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
            while (tail->next) tail = tail->next;      /* merged run ke end par jao */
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
