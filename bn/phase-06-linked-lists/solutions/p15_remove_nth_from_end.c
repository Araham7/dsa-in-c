/* সমস্যা 15: এক পাসে শেষ থেকে n-তম node সরাও।
 *   [1,2,3,4,5], n = 2 -> [1,2,3,5]
 * Dummy + দুটি পয়েন্টার: 'lead' dummy থেকে n+1 ধাপ চালাও, তারপর দুটোকে
 * lead NULL না হওয়া পর্যন্ত চালাও; 'trail' তখন delete হওয়া node-এর ঠিক আগে।
 */
#include <assert.h>
#include "list_util.h"

Node *remove_nth_from_end(Node *head, int n)
{
    Node dummy = {0, head}, *lead = &dummy, *trail = &dummy;
    for (int i = 0; i <= n; i++) { if (!lead) return head; lead = lead->next; }   /* n > length: অপরিবর্তিত */
    while (lead) { lead = lead->next; trail = trail->next; }
    Node *victim = trail->next;
    trail->next = victim->next;
    free(victim);
    return dummy.next;
}

int main(void)
{
    int a[30], w[30];
    for (int len = 1; len <= 30; len++)
        for (int n = 1; n <= len; n++) {
            for (int i = 0; i < len; i++) a[i] = i;
            int k = 0;
            for (int i = 0; i < len; i++) if (i != len - n) w[k++] = a[i];
            Node *h = remove_nth_from_end(from_array(a, len), n);
            assert(equals_array(h, w, k));
            free_list(&h);
        }
    printf("p15 OK\n");
    return 0;
}
