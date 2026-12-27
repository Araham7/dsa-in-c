/* Problem 01: Length of a list (iterative and recursive) and the sum of its
 *             values; also check whether the length is even WITHOUT counting
 *             (move two steps at a time).
 */
#include <assert.h>
#include "list_util.h"

int len_iter(const Node *h) { int n = 0; for (; h; h = h->next) n++; return n; }
int len_rec(const Node *h)  { return h ? 1 + len_rec(h->next) : 0; }

int is_even_length(const Node *h)
{
    while (h && h->next) h = h->next->next;    /* jump pairs */
    return h == NULL;                           /* nothing left over -> even */
}

int main(void)
{
    int a[100];
    for (int n = 0; n <= 100; n++) {
        for (int i = 0; i < n; i++) a[i] = i;
        Node *h = from_array(a, n);
        assert(len_iter(h) == n && len_rec(h) == n && is_even_length(h) == (n % 2 == 0));
        free_list(&h);
    }
    printf("p01 OK\n");
    return 0;
}
