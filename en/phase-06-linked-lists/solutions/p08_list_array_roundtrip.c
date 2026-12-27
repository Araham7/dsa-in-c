/* Problem 08: (a) count occurrences of a value  (b) list -> NEW array (malloc)
 *             (c) array -> list in REVERSE order using push_front only
 *             (d) deep copy of a list (new nodes; the copy must be independent)
 */
#include <assert.h>
#include "list_util.h"

int count(const Node *h, int v) { int c = 0; for (; h; h = h->next) c += h->data == v; return c; }

int *list_to_new_array(const Node *h, int *n)
{
    *n = 0;
    for (const Node *c = h; c; c = c->next) (*n)++;
    int *a = malloc((*n ? *n : 1) * sizeof *a);
    if (!a) return NULL;
    to_array(h, a);
    return a;
}

Node *reversed_from_array(const int *a, int n)
{
    Node *h = NULL;
    for (int i = 0; i < n; i++) { Node *x = new_node(a[i]); x->next = h; h = x; }
    return h;
}

Node *copy_list(const Node *h)
{
    Node dummy = {0, NULL}, *t = &dummy;
    for (; h; h = h->next) { t->next = new_node(h->data); t = t->next; }
    return dummy.next;
}

int main(void)
{
    int a[] = {5, 3, 5, 1, 5}, r[] = {5, 1, 5, 3, 5}, n;
    Node *h = from_array(a, 5);
    assert(count(h, 5) == 3 && count(h, 9) == 0);
    int *arr = list_to_new_array(h, &n);
    assert(n == 5 && arr[3] == 1);
    free(arr);
    Node *rv = reversed_from_array(a, 5);
    assert(equals_array(rv, r, 5));
    Node *cp = copy_list(h);
    cp->data = 99;                                   /* changing the copy ... */
    assert(h->data == 5 && cp != h);                 /* ... doesn't touch the original */
    free_list(&h); free_list(&rv); free_list(&cp);
    printf("p08 OK\n");
    return 0;
}
