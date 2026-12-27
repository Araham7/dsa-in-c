/* সমস্যা 13: প্রতি দুটি পাশাপাশি NODE অদলবদল করো (link বদলাও, মান নয়)।
 *   [1,2,3,4,5] -> [2,1,4,3,5]
 *   prev -> a -> b -> rest    হয়ে যায়    prev -> b -> a -> rest
 */
#include <assert.h>
#include "list_util.h"

Node *swap_pairs(Node *head)
{
    Node dummy = {0, head}, *prev = &dummy;
    while (prev->next && prev->next->next) {
        Node *a = prev->next, *b = a->next;
        a->next = b->next;
        b->next = a;
        prev->next = b;
        prev = a;                         /* a এখন জোড়ার দ্বিতীয় */
    }
    return dummy.next;
}

int main(void)
{
    int b[40], w[40];
    for (int n = 0; n <= 40; n++) {
        for (int i = 0; i < n; i++) b[i] = w[i] = i;
        for (int i = 0; i + 1 < n; i += 2) { w[i] = b[i + 1]; w[i + 1] = b[i]; }
        Node *h = from_array(b, n);
        Node *second = h && h->next ? h->next : NULL;
        h = swap_pairs(h);
        assert(equals_array(h, w, n));
        if (second) assert(h == second);           /* node সরেছে, মান নয় */
        free_list(&h);
    }
    printf("p13 OK\n");
    return 0;
}
