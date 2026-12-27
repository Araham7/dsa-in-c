/* Problem 21: k sorted lists ko ek mein merge karo.
 *   Divide and conquer: lists[0..k/2) aur lists[k/2..k) ko recursively merge karo, phir
 *   dono results merge karo. Har node log k merges mein hissa leta hai -> O(N log k).
 *   (Ek-ek karke accumulator mein merge karna O(N k) hota.)
 */
#include <assert.h>
#include <stdlib.h>
#include "list_util.h"

static Node *merge(Node *a, Node *b)
{
    Node d = {0, NULL}, *t = &d;
    while (a && b) { if (a->data <= b->data) { t->next = a; a = a->next; } else { t->next = b; b = b->next; } t = t->next; }
    t->next = a ? a : b;
    return d.next;
}

Node *merge_k(Node **lists, int lo, int hi)      /* [lo, hi) */
{
    if (lo >= hi) return NULL;
    if (hi - lo == 1) return lists[lo];
    int mid = lo + (hi - lo) / 2;
    return merge(merge_k(lists, lo, mid), merge_k(lists, mid, hi));
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    Node *lists[30];
    int buf[60], all[30 * 60];
    for (int t = 0; t < 200; t++) {
        int k = rnd(0, 30), total = 0;
        for (int i = 0; i < k; i++) {
            int n = rnd(0, 60);
            for (int j = 0; j < n; j++) all[total++] = buf[j] = rnd(-100, 100);
            qsort(buf, n, sizeof(int), cmp);
            lists[i] = from_array(buf, n);
        }
        qsort(all, total, sizeof(int), cmp);
        Node *h = merge_k(lists, 0, k);
        assert(equals_array(h, all, total));
        free_list(&h);
    }
    printf("p21 OK\n");
    return 0;
}
