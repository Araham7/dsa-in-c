/*
 * 03_delete_operations.c
 * ----------------------
 * विषय : मेमोरी leak किए या ज़ंजीर तोड़े बिना nodes delete करना।
 *
 *   prev के बाद वाला node delete करें:
 *     victim = prev->next
 *     prev->next = victim->next     (उसे छोड़कर आगे)
 *     free(victim)                  (सिर्फ़ तब जब victim->next की ज़रूरत न रहे)
 *
 *   [10]-->[20]-->[30]     20 delete:   [10]------->[30]      free([20])
 *
 * HEAD delete करना विशेष मामला है: कॉलर का head पॉइंटर बदलना चाहिए,
 * इसलिए ये फ़ंक्शन Node **head लेते हैं।
 */

#include <assert.h>
#include "list_util.h"

int pop_front(Node **head, int *out)
{
    if (!*head) return 0;                 /* ख़ाली */
    Node *victim = *head;
    *head = victim->next;
    if (out) *out = victim->data;
    free(victim);
    return 1;
}

int pop_back(Node **head, int *out)
{
    if (!*head) return 0;
    if (!(*head)->next) return pop_front(head, out);    /* सिर्फ़ एक node */
    Node *cur = *head;
    while (cur->next->next) cur = cur->next;            /* आख़िरी से पहले वाले पर रुकें */
    if (out) *out = cur->next->data;
    free(cur->next);
    cur->next = NULL;
    return 1;
}

/* मान v वाला पहला node delete करें (prev पॉइंटर वाला प्रसिद्ध संस्करण) */
int delete_value(Node **head, int v)
{
    Node *prev = NULL, *cur = *head;
    while (cur && cur->data != v) { prev = cur; cur = cur->next; }
    if (!cur) return 0;                  /* नहीं मिला */
    if (prev) prev->next = cur->next;    /* बीच या अंत */
    else *head = cur->next;              /* वह head था */
    free(cur);
    return 1;
}

/* मान v वाले सभी nodes delete करें - pointer-to-pointer संस्करण: कोई prev नहीं, कोई विशेष मामला नहीं */
int delete_all(Node **head, int v)
{
    int removed = 0;
    Node **link = head;
    while (*link) {
        if ((*link)->data == v) {
            Node *victim = *link;
            *link = victim->next;        /* जो भी victim की ओर point करता था अब उसे छोड़कर आगे */
            free(victim);
            removed++;
        } else {
            link = &(*link)->next;
        }
    }
    return removed;
}

/* index pos (0-based) वाला node delete करें; ऐसा node न हो तो 0 लौटाएँ */
int delete_at(Node **head, int pos)
{
    if (pos < 0) return 0;
    Node **link = head;
    for (int i = 0; i < pos && *link; i++) link = &(*link)->next;   /* link -> node pos का पॉइंटर */
    if (!*link) return 0;                /* list pos + 1 से छोटी */
    Node *victim = *link;
    *link = victim->next;
    free(victim);
    return 1;
}

int main(void)
{
    int a[] = {3, 1, 3, 4, 3, 5, 3};
    Node *h = from_array(a, 7);
    int x;
    assert(pop_front(&h, &x) && x == 3);       /* 1 3 4 3 5 3 */
    assert(pop_back(&h, &x) && x == 3);        /* 1 3 4 3 5 */
    assert(delete_value(&h, 4));               /* 1 3 3 5 */
    assert(!delete_value(&h, 42));
    assert(delete_all(&h, 3) == 2);            /* 1 5 */
    int e[] = {1, 5};
    assert(equals_array(h, e, 2));
    assert(delete_at(&h, 1) && !delete_at(&h, 5));   /* 1 */
    print_list(h);
    assert(pop_front(&h, &x) && x == 1 && h == NULL && !pop_front(&h, &x));
    return 0;
}
