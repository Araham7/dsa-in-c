/* সমস্যা 01: List-এর দৈর্ঘ্য (iterative আর recursive) আর মানের যোগফল;
 *             সাথে না গুনে যাচাই করো দৈর্ঘ্য জোড় কিনা
 *             (একবারে দুই ধাপ চলো)।
 */
#include <assert.h>
#include "list_util.h"

int len_iter(const Node *h) { int n = 0; for (; h; h = h->next) n++; return n; }
int len_rec(const Node *h)  { return h ? 1 + len_rec(h->next) : 0; }

int is_even_length(const Node *h)
{
    while (h && h->next) h = h->next->next;    /* জোড়ায় লাফাও */
    return h == NULL;                           /* কিছু বাকি নেই -> জোড় */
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
