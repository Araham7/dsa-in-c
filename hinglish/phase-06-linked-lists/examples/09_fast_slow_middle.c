/*
 * 09_fast_slow_middle.c
 * ---------------------
 * Topic : Fast aur slow pointers ("kachhua aur khargosh").
 *
 * MIDDLE: slow 1 step chalta hai, fast 2. Jab fast aakhir tak pahunche, slow
 * beech mein hai - ek pass, length ki zaroorat nahi.
 *   1 2 3 4 5   -> 3            1 2 3 4 5 6  -> 4 (doosra beech)
 *
 * AAKHIR SE N-TH: pehle 'lead' ko n steps aage le jao; phir dono saath chalao.
 * Jab lead aakhir se gir jaaye, 'trail' aakhir se n nodes door hai.
 *   [1 2 3 4 5], n = 2 -> 4
 */

#include <assert.h>
#include "list_util.h"

Node *middle(Node *head)                    /* even length ke liye doosra beech */
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node *middle_first(Node *head)              /* even length ke liye pehla beech (todne ke liye kaam ka) */
{
    if (!head) return NULL;
    Node *slow = head, *fast = head->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

Node *nth_from_end(Node *head, int n)       /* n = 1 aakhri node hai */
{
    Node *lead = head, *trail = head;
    for (int i = 0; i < n; i++) {
        if (!lead) return NULL;             /* list n se chhoti */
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
        assert(middle(h)->data == n / 2 + 1);           /* doosra beech */
        assert(middle_first(h)->data == (n + 1) / 2);   /* pehla beech */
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
