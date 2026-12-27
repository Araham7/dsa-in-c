/*
 * 10_floyd_cycle.c
 * ----------------
 * विषय : Floyd का cycle detection - क्या list ख़ुद पर वापस loop करती है?
 *
 *   1 -> 2 -> 3 -> 4 -> 5
 *             ^         |
 *             +---------+         (5->next = 3: 3 से शुरू होने वाली लंबाई 3 की cycle)
 *
 * 1. DETECT: slow +1, fast +2। अगर cycle है, fast slow को lap करता है और वे cycle के
 *    अंदर मिलते हैं (fast हर चाल में 1 कदम आगे निकलता है)। अगर fast NULL से टकराए: कोई cycle नहीं।
 * 2. START: एक पॉइंटर वापस head पर रखें; दोनों को 1 से हिलाएँ। वे cycle की
 *    शुरुआत पर मिलते हैं। क्यों: अगर cycle से पहले की पूँछ की लंबाई a है और वे
 *    cycle (लंबाई c) में b कदम अंदर मिले, तो 2(a + b) = a + b + kc, इसलिए
 *    a = kc - b: मिलने के बिंदु से a कदम चलने पर cycle की शुरुआत आती है।
 * 3. LENGTH: मिलने के बिंदु से, वापस आने तक चलें: c कदम।
 * O(n) समय, O(1) मेमोरी (visited ऐरे नहीं चाहिए)।
 */

#include <assert.h>
#include "list_util.h"

Node *meeting_point(Node *head)
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return slow;      /* cycle मिली */
    }
    return NULL;                            /* fast अंत तक पहुँचा: कोई cycle नहीं */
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
        for (int start = -1; start < n; start++) {        /* start = -1: कोई cycle नहीं */
            int a[15];
            for (int i = 0; i < n; i++) a[i] = i;
            Node *h = from_array(a, n), *tail = h, *entry = NULL;
            while (tail->next) tail = tail->next;
            if (start >= 0) {
                entry = h;
                for (int i = 0; i < start; i++) entry = entry->next;
                tail->next = entry;                      /* cycle बनाएँ */
            }
            assert(cycle_start(h) == entry);
            assert(cycle_length(h) == (start >= 0 ? n - start : 0));
            tail->next = NULL;                           /* free से पहले इसे तोड़ें! */
            free_list(&h);
        }
    printf("Floyd verified for every list of 1..15 nodes and every cycle position\n");
    return 0;
}
