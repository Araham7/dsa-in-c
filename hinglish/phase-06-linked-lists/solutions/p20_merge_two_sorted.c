/* Problem 20: Do sorted lists ko dobara jodkar merge karo (naye nodes nahi). Verify karo ki
 *             result theek asli nodes use karta hai aur sorted & stable hai.
 */
#include <assert.h>
#include <stdlib.h>
#include "list_util.h"

Node *merge(Node *a, Node *b)
{
    Node d = {0, NULL}, *t = &d;
    while (a && b) {
        if (a->data <= b->data) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return d.next;
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    int x[100], y[100], z[200];
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 100), m = rnd(0, 100);
        for (int i = 0; i < n; i++) z[i] = x[i] = rnd(0, 50);
        for (int i = 0; i < m; i++) z[n + i] = y[i] = rnd(0, 50);
        qsort(x, n, sizeof(int), cmp); qsort(y, m, sizeof(int), cmp); qsort(z, n + m, sizeof(int), cmp);
        Node *h = merge(from_array(x, n), from_array(y, m));
        assert(equals_array(h, z, n + m));
        free_list(&h);
    }
    printf("p20 OK\n");
    return 0;
}
