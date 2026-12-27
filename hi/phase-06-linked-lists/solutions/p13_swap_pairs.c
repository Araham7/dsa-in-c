/* प्रश्न 13: हर दो पास-पास के NODES स्वैप करें (links बदलें, मान नहीं)।
 *   [1,2,3,4,5] -> [2,1,4,3,5]
 *   prev -> a -> b -> rest    बन जाता है    prev -> b -> a -> rest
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
        prev = a;                         /* a अब जोड़ी का दूसरा है */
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
        if (second) assert(h == second);           /* nodes हिले, मान नहीं */
        free_list(&h);
    }
    printf("p13 OK\n");
    return 0;
}
