/* Problem 14: Ek pass mein beech ka node. Even length ke liye DOOSRA beech return karo.
 *             Phir beech ka node delete karo (even length ke liye, doosra beech).
 *   [1,2,3,4,5] -> beech 3, delete ke baad [1,2,4,5]
 * Delete karne ke liye beech se PEHLE wala node chahiye: fast ko do steps aage se shuru karo.
 */
#include <assert.h>
#include "list_util.h"

Node *middle(Node *h)
{
    Node *s = h, *f = h;
    while (f && f->next) { s = s->next; f = f->next->next; }
    return s;
}

Node *delete_middle(Node *head)
{
    if (!head || !head->next) { free(head); return NULL; }
    Node *slow = head, *fast = head->next->next;   /* slow beech se theek PEHLE rukta hai */
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    Node *mid = slow->next;
    slow->next = mid->next;
    free(mid);
    return head;
}

int main(void)
{
    int a[40], w[40];
    for (int n = 1; n <= 40; n++) {
        for (int i = 0; i < n; i++) a[i] = i;
        Node *h = from_array(a, n);
        assert(middle(h)->data == n / 2);
        int k = 0;
        for (int i = 0; i < n; i++) if (i != n / 2) w[k++] = a[i];
        h = delete_middle(h);
        assert(equals_array(h, w, k));
        free_list(&h);
    }
    printf("p14 OK\n");
    return 0;
}
