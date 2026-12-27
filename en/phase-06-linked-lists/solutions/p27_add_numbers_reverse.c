/* Problem 27: Add two non-negative numbers stored digit by digit in REVERSE order.
 *   (2 -> 4 -> 3) + (5 -> 6 -> 4) = 7 -> 0 -> 8     (342 + 465 = 807)
 * Walk both with a carry, building the answer with a dummy node.
 * Checked against long long arithmetic.
 */
#include <assert.h>
#include "list_util.h"

Node *add(const Node *a, const Node *b)
{
    Node d = {0, NULL}, *t = &d;
    int carry = 0;
    while (a || b || carry) {
        int s = carry + (a ? a->data : 0) + (b ? b->data : 0);
        t->next = new_node(s % 10);
        t = t->next;
        carry = s / 10;
        a = a ? a->next : NULL;
        b = b ? b->next : NULL;
    }
    return d.next;
}

static Node *num_to_list(long long x)
{
    Node d = {0, NULL}, *t = &d;
    do { t->next = new_node((int)(x % 10)); t = t->next; x /= 10; } while (x);
    return d.next;
}
static long long list_to_num(const Node *h) { long long v = 0, p = 1; for (; h; h = h->next, p *= 10) v += h->data * p; return v; }

int main(void)
{
    for (int t = 0; t < 2000; t++) {
        long long x = (long long)rnd(0, 1000000000) * rnd(0, 1000), y = rnd(0, 1000000000);
        Node *a = num_to_list(x), *b = num_to_list(y), *s = add(a, b);
        assert(list_to_num(s) == x + y);
        free_list(&a); free_list(&b); free_list(&s);
    }
    printf("p27 OK\n");
    return 0;
}
