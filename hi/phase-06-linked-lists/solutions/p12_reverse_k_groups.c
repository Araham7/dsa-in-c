/* प्रश्न 12: k के समूहों में उलटें। रूप: आख़िरी समूह को भी उलटें चाहे
 *             उसमें k से कम nodes हों (flag 'partial')।
 *   [1..8], k=3:  partial=0 -> 3 2 1 6 5 4 7 8     partial=1 -> 3 2 1 6 5 4 8 7
 * Recursive रूप: पहले k nodes उलटें, फिर
 * reverse_k(बाकी) को इस समूह के नए tail से जोड़ें।
 */
#include <assert.h>
#include "list_util.h"

Node *reverse_k(Node *head, int k, int partial)
{
    Node *probe = head;
    int cnt = 0;
    while (probe && cnt < k) { probe = probe->next; cnt++; }
    if (cnt == 0 || (cnt < k && !partial)) return head;     /* छोटी पूँछ वैसी ही छोड़ें */
    Node *prev = NULL, *cur = head;
    for (int i = 0; i < cnt; i++) { Node *nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
    head->next = reverse_k(cur, k, partial);                /* पुराना head अब समूह का tail है */
    return prev;
}

int main(void)
{
    int a[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    int e0[] = {3, 2, 1, 6, 5, 4, 7, 8}, e1[] = {3, 2, 1, 6, 5, 4, 8, 7};
    Node *h = reverse_k(from_array(a, 8), 3, 0);
    assert(equals_array(h, e0, 8));
    free_list(&h);
    h = reverse_k(from_array(a, 8), 3, 1);
    assert(equals_array(h, e1, 8));
    free_list(&h);
    int b[50], w[50];
    for (int n = 0; n <= 50; n++)
        for (int k = 1; k <= 7; k++)
            for (int p = 0; p <= 1; p++) {
                for (int i = 0; i < n; i++) b[i] = i;
                for (int g = 0; g < n; g += k) {
                    int end = g + k <= n ? g + k : n;
                    for (int i = g; i < end; i++) w[i] = (end - g == k || p) ? b[g + end - 1 - i] : b[i];
                }
                h = reverse_k(from_array(b, n), k, p);
                assert(equals_array(h, w, n));
                free_list(&h);
            }
    printf("p12 OK\n");
    return 0;
}
