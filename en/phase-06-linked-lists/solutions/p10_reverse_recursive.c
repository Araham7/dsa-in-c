/* Problem 10: Reverse a list recursively, two ways:
 *   (a) "reverse the rest, then hook me on the end"
 *   (b) tail-recursive helper with an accumulator: rev(cur, prev)
 */
#include <assert.h>
#include "list_util.h"

Node *reverse_a(Node *h)
{
    if (!h || !h->next) return h;
    Node *rest = reverse_a(h->next);
    h->next->next = h;
    h->next = NULL;
    return rest;
}

static Node *rev_acc(Node *cur, Node *prev)
{
    if (!cur) return prev;
    Node *next = cur->next;
    cur->next = prev;
    return rev_acc(next, cur);
}
Node *reverse_b(Node *h) { return rev_acc(h, NULL); }

int main(void)
{
    int a[200], r[200];
    for (int t = 0; t < 200; t++) {
        int n = rnd(0, 200);
        for (int i = 0; i < n; i++) a[i] = i * 3;
        for (int i = 0; i < n; i++) r[i] = a[n - 1 - i];
        Node *h = reverse_a(from_array(a, n));
        assert(equals_array(h, r, n));
        h = reverse_b(h);
        assert(equals_array(h, a, n));
        free_list(&h);
    }
    printf("p10 OK\n");
    return 0;
}
