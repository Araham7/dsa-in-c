/* प्रश्न 01: List की लंबाई (iterative और recursive) और उसके मानों का योग;
 *             साथ ही बिना गिने जाँचें कि लंबाई सम है
 *             (एक बार में दो कदम चलें)।
 */
#include <assert.h>
#include "list_util.h"

int len_iter(const Node *h) { int n = 0; for (; h; h = h->next) n++; return n; }
int len_rec(const Node *h)  { return h ? 1 + len_rec(h->next) : 0; }

int is_even_length(const Node *h)
{
    while (h && h->next) h = h->next->next;    /* जोड़ियाँ कूदें */
    return h == NULL;                           /* कुछ नहीं बचा -> सम */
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
