/*
 * 07_circular_list.c
 * ------------------
 * विषय : Circular linked list - आख़िरी node वापस पहले की ओर point करता है।
 *
 *        +--------------------------------+
 *        v                                |
 *      [1] --> [2] --> [3] --> [4] -------+
 *                               ^
 *                              tail   (tail->next head है!)
 *
 * सिर्फ़ TAIL पॉइंटर रखने से दोनों सिरों का O(1) access मिलता है:
 *   head = tail->next
 *   आगे insert: new->next = tail->next; tail->next = new
 *   पीछे insert : वही, फिर tail = new
 * Traversal को शुरुआत पर वापस आने पर रुकना चाहिए (कोई NULL नहीं है)।
 * उपयोग: round-robin scheduling, multiplayer बारी, Josephus समस्या।
 */

#include <assert.h>
#include "list_util.h"

void cpush_front(Node **tail, int v)
{
    Node *n = new_node(v);
    if (!*tail) { n->next = n; *tail = n; return; }     /* अकेला node ख़ुद की ओर point करता है */
    n->next = (*tail)->next;
    (*tail)->next = n;
}

void cpush_back(Node **tail, int v)
{
    cpush_front(tail, v);
    *tail = (*tail)->next;                              /* नया आगे वाला tail बन जाता है */
}

int clength(const Node *tail)
{
    if (!tail) return 0;
    int n = 0;
    const Node *c = tail->next;
    do { n++; c = c->next; } while (c != tail->next);   /* head पर वापस आने पर रुकें */
    return n;
}

void cprint(const Node *tail)
{
    if (!tail) { printf("(empty)\n"); return; }
    const Node *c = tail->next;
    do { printf("%d ", c->data); c = c->next; } while (c != tail->next);
    printf("(back to %d)\n", tail->next->data);
}

/* NOTE: नाम cfree() नहीं - glibc में उस नाम का एक पुराना library फ़ंक्शन पहले से है,
   और उसे दोबारा इस्तेमाल करना valgrind जैसे tools को भ्रमित करता है। Library नामों से बचें! */
void circular_free(Node **tail)
{
    if (!*tail) return;
    Node *head = (*tail)->next;
    (*tail)->next = NULL;                               /* घेरा तोड़ें, फिर साधारण free करें */
    free_list(&head);
    *tail = NULL;
}

/* Josephus: घेरे में n लोग, हर k-वाँ हटाया जाता है; आख़िरी कौन? (1-based) */
int josephus(int n, int k)
{
    Node *tail = NULL;
    for (int i = 1; i <= n; i++) cpush_back(&tail, i);
    Node *prev = tail;                                  /* वर्तमान व्यक्ति से पहले का node */
    while (prev->next != prev) {                        /* एक से ज़्यादा बचे */
        for (int s = 1; s < k; s++) prev = prev->next;  /* k-1 कदम चलें */
        Node *out = prev->next;
        prev->next = out->next;                         /* k-वाँ हटाएँ */
        free(out);
    }
    int survivor = prev->data;
    free(prev);
    return survivor;
}

int main(void)
{
    Node *tail = NULL;
    for (int i = 1; i <= 4; i++) cpush_back(&tail, i);
    cpush_front(&tail, 0);
    cprint(tail);
    assert(clength(tail) == 5 && tail->data == 4 && tail->next->data == 0);
    circular_free(&tail);

    assert(josephus(7, 3) == 4 && josephus(1, 5) == 1);
    printf("Josephus(41, 3): survivor %d\n", josephus(41, 3));
    return 0;
}
