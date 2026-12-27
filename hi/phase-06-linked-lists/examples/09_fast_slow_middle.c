/*
 * 09_fast_slow_middle.c
 * ---------------------
 * विषय : Fast और slow pointers ("कछुआ और ख़रगोश")।
 *
 * MIDDLE: slow 1 कदम चलता है, fast 2। जब fast अंत तक पहुँचे, slow
 * बीच में है - एक पास, लंबाई की ज़रूरत नहीं।
 *   1 2 3 4 5   -> 3            1 2 3 4 5 6  -> 4 (दूसरा मध्य)
 *
 * अंत से N-वाँ: पहले 'lead' को n कदम आगे ले जाएँ; फिर दोनों साथ चलाएँ।
 * जब lead अंत से गिर जाए, 'trail' अंत से n nodes दूर है।
 *   [1 2 3 4 5], n = 2 -> 4
 */

#include <assert.h>
#include "list_util.h"

Node *middle(Node *head)                    /* सम लंबाई के लिए दूसरा मध्य */
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node *middle_first(Node *head)              /* सम लंबाई के लिए पहला मध्य (तोड़ने के लिए काम का) */
{
    if (!head) return NULL;
    Node *slow = head, *fast = head->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

Node *nth_from_end(Node *head, int n)       /* n = 1 आख़िरी node है */
{
    Node *lead = head, *trail = head;
    for (int i = 0; i < n; i++) {
        if (!lead) return NULL;             /* list n से छोटी */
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
        assert(middle(h)->data == n / 2 + 1);           /* दूसरा मध्य */
        assert(middle_first(h)->data == (n + 1) / 2);   /* पहला मध्य */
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
