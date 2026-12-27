/*
 * 10_floyd_cycle.c
 * ----------------
 * Topic : Floyd ka cycle detection - kya list khud par wapas loop karti hai?
 *
 *   1 -> 2 -> 3 -> 4 -> 5
 *             ^         |
 *             +---------+         (5->next = 3: 3 se shuru hone wali length 3 ki cycle)
 *
 * 1. DETECT: slow +1, fast +2. Agar cycle hai, fast slow ko lap karta hai aur woh cycle ke
 *    andar MILTE hain (fast har move mein 1 step aage nikalta hai). Agar fast NULL se takraye: koi cycle nahi.
 * 2. START: ek pointer wapas head par rakho; dono ko 1 se hilao. Woh cycle ki
 *    shuruaat par milte hain. Kyun: agar cycle se pehle ki poonchh ki length a hai aur woh
 *    cycle (length c) mein b steps andar mile, to 2(a + b) = a + b + kc, isliye
 *    a = kc - b: milne ke point se a steps chalne par cycle ki shuruaat aati hai.
 * 3. LENGTH: milne ke point se, wapas aane tak chalo: c steps.
 * O(n) time, O(1) memory (visited array nahi chahiye).
 */

#include <assert.h>
#include "list_util.h"

Node *meeting_point(Node *head)
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return slow;      /* cycle mili */
    }
    return NULL;                            /* fast aakhir tak pahuncha: koi cycle nahi */
}

Node *cycle_start(Node *head)
{
    Node *m = meeting_point(head);
    if (!m) return NULL;
    Node *a = head;
    while (a != m) { a = a->next; m = m->next; }
    return a;
}

int cycle_length(Node *head)
{
    Node *m = meeting_point(head);
    if (!m) return 0;
    int len = 1;
    for (Node *c = m->next; c != m; c = c->next) len++;
    return len;
}

int main(void)
{
    for (int n = 1; n <= 15; n++)
        for (int start = -1; start < n; start++) {        /* start = -1: koi cycle nahi */
            int a[15];
            for (int i = 0; i < n; i++) a[i] = i;
            Node *h = from_array(a, n), *tail = h, *entry = NULL;
            while (tail->next) tail = tail->next;
            if (start >= 0) {
                entry = h;
                for (int i = 0; i < start; i++) entry = entry->next;
                tail->next = entry;                      /* cycle banao */
            }
            assert(cycle_start(h) == entry);
            assert(cycle_length(h) == (start >= 0 ? n - start : 0));
            tail->next = NULL;                           /* free se pehle ise todo! */
            free_list(&h);
        }
    printf("Floyd verified for every list of 1..15 nodes and every cycle position\n");
    return 0;
}
