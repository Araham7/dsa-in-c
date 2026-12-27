/*
 * 13_reverse_k_group.c
 * --------------------
 * विषय : Nodes को k के समूहों में उलटें; k से छोटा बचा समूह
 *         वैसा ही रहता है।
 *   1 2 3 4 5, k = 2 -> 2 1 4 3 5         k = 3 -> 3 2 1 4 5
 *
 * हर समूह के लिए: जाँचें k nodes मौजूद हैं, उन्हें in place उलटें, फिर सिलें:
 *   (पिछले समूह का tail) -> (नए समूह का head) ... (नए समूह का tail) -> (बाकी)
 * Dummy node पहले समूह को भी एक "पिछला tail" देता है।
 */

#include <assert.h>
#include "list_util.h"

Node *reverse_k(Node *head, int k)
{
    Node dummy = {0, head}, *group_prev = &dummy;
    for (;;) {
        Node *kth = group_prev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;     /* इस समूह का k-वाँ node */
        if (!kth) break;                                         /* k से कम बचे */
        Node *group_next = kth->next;
        Node *prev = group_next, *cur = group_prev->next;        /* उलटें: नया tail group_next से जुड़ता है */
        while (cur != group_next) {
            Node *nx = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nx;
        }
        Node *old_first = group_prev->next;                      /* समूह का tail बन जाता है */
        group_prev->next = kth;                                  /* kth नया समूह head है */
        group_prev = old_first;
    }
    return dummy.next;
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    Node *h = reverse_k(from_array(a, 5), 2);
    int e2[] = {2, 1, 4, 3, 5};
    assert(equals_array(h, e2, 5));
    free_list(&h);
    h = reverse_k(from_array(a, 5), 3);
    int e3[] = {3, 2, 1, 4, 5};
    assert(equals_array(h, e3, 5));
    print_list(h);
    free_list(&h);

    int b[40], want[40];
    for (int n = 0; n <= 40; n++)
        for (int k = 1; k <= 6; k++) {
            for (int i = 0; i < n; i++) b[i] = i;
            for (int g = 0; g + k <= n; g += k)                  /* ऐरे से अपेक्षित परिणाम */
                for (int i = 0; i < k; i++) want[g + i] = b[g + k - 1 - i];
            for (int i = n - n % k; i < n; i++) want[i] = b[i];
            h = reverse_k(from_array(b, n), k);
            assert(equals_array(h, want, n));
            free_list(&h);
        }
    return 0;
}
