/* সমস্যা 14: এক পাসে মাঝের node। জোড় দৈর্ঘ্যে দ্বিতীয় মধ্য ফেরত দাও।
 *             তারপর মাঝের node delete করো (জোড় দৈর্ঘ্যে দ্বিতীয় মধ্য)।
 *   [1,2,3,4,5] -> মধ্য 3, delete-এর পর [1,2,4,5]
 * Delete করতে মধ্যের আগের node লাগে: fast দুই ধাপ এগিয়ে শুরু করো।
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
    Node *slow = head, *fast = head->next->next;   /* slow মধ্যের ঠিক আগে থামে */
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
