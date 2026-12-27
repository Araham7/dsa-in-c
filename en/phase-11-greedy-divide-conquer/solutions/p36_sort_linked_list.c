/* Problem 36: Sort a LINKED LIST in O(n log n) time.
 *   (a) top-down merge sort: split at the middle (slow/fast pointers), sort both
 *       halves, merge.  O(log n) recursion depth.
 *   (b) BOTTOM-UP merge sort: merge runs of size 1, 2, 4, ... in place by relinking.
 *       O(1) extra memory - no recursion at all (good for embedded).
 * Merge sort is the natural choice for lists: no random access is needed, and
 * merging relinks nodes instead of copying. Both are STABLE.
 * Checked against qsort of the values, plus a stability check.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct L { int val, id; struct L *next; } L;

static L *merge(L *a, L *b)
{
    L d = {0, 0, NULL}, *t = &d;
    while (a && b) { if (a->val <= b->val) { t->next = a; a = a->next; } else { t->next = b; b = b->next; } t = t->next; }   /* <= keeps it stable */
    t->next = a ? a : b;
    return d.next;
}

L *sort_top_down(L *h)
{
    if (!h || !h->next) return h;
    L *slow = h, *fast = h->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    L *right = slow->next;
    slow->next = NULL;                                 /* cut in two */
    return merge(sort_top_down(h), sort_top_down(right));
}

static L *split(L *h, int k)                           /* cut after k nodes, return the rest */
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
            while (tail->next) tail = tail->next;      /* move to the end of the merged run */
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
