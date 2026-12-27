/* Problem 02: (a) index of the first node with value key (-1 if absent)
 *             (b) value of the k-th node (0-based), via an out-parameter
 *             (c) recursive search returning 1/0
 */
#include <assert.h>
#include "list_util.h"

int index_of(const Node *h, int key)
{
    for (int i = 0; h; h = h->next, i++) if (h->data == key) return i;
    return -1;
}

int get_kth(const Node *h, int k, int *out)
{
    if (k < 0) return 0;
    while (h && k--) h = h->next;
    if (!h) return 0;
    *out = h->data;
    return 1;
}

int contains_rec(const Node *h, int key) { return h && (h->data == key || contains_rec(h->next, key)); }

int main(void)
{
    int a[] = {4, 8, 15, 16, 23, 42}, v;
    Node *h = from_array(a, 6);
    assert(index_of(h, 16) == 3 && index_of(h, 5) == -1);
    assert(get_kth(h, 5, &v) && v == 42 && !get_kth(h, 6, &v) && !get_kth(h, -1, &v));
    assert(contains_rec(h, 23) && !contains_rec(h, 7));
    free_list(&h);
    printf("p02 OK\n");
    return 0;
}
