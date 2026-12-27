/*
 * 09_fast_slow_middle.c
 * ---------------------
 * বিষয় : Fast আর slow pointers ("কচ্ছপ আর খরগোশ")।
 *
 * MIDDLE: slow 1 ধাপ চলে, fast 2। fast শেষে পৌঁছালে slow
 * মাঝখানে - এক পাস, দৈর্ঘ্য লাগে না।
 *   1 2 3 4 5   -> 3            1 2 3 4 5 6  -> 4 (দ্বিতীয় মধ্য)
 *
 * শেষ থেকে N-তম: আগে 'lead' n ধাপ এগোও; তারপর দুটো একসাথে চালাও।
 * lead শেষ পেরোলে 'trail' শেষ থেকে n node দূরে।
 *   [1 2 3 4 5], n = 2 -> 4
 */

#include <assert.h>
#include "list_util.h"

Node *middle(Node *head)                    /* জোড় দৈর্ঘ্যে দ্বিতীয় মধ্য */
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node *middle_first(Node *head)              /* জোড় দৈর্ঘ্যে প্রথম মধ্য (ভাঙার কাজে) */
{
    if (!head) return NULL;
    Node *slow = head, *fast = head->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

Node *nth_from_end(Node *head, int n)       /* n = 1 হলো শেষ node */
{
    Node *lead = head, *trail = head;
    for (int i = 0; i < n; i++) {
        if (!lead) return NULL;             /* list n-এর চেয়ে ছোট */
        lead = lead->next;
    }
    while (lead) { lead = lead->next; trail = trail->next; }
    return trail;
}

int main(void)
{
    for (int n = 1; n <= 12; n++) {
        int a[12];
        for (int i = 0; i < n; i++) a[i] = i + 1;
        Node *h = from_array(a, n);
        assert(middle(h)->data == n / 2 + 1);           /* দ্বিতীয় মধ্য */
        assert(middle_first(h)->data == (n + 1) / 2);   /* প্রথম মধ্য */
        for (int k = 1; k <= n; k++) assert(nth_from_end(h, k)->data == n - k + 1);
        assert(nth_from_end(h, n + 1) == NULL);
        free_list(&h);
    }
    int b[] = {1, 2, 3, 4, 5, 6};
    Node *h = from_array(b, 6);
    printf("middle of 1..6: %d (second), %d (first)\n", middle(h)->data, middle_first(h)->data);
    free_list(&h);
    return 0;
}
