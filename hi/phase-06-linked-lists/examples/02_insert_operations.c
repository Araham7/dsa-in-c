/*
 * 02_insert_operations.c
 * ----------------------
 * विषय : Nodes insert करना। HEAD बदल सकने वाले फ़ंक्शन Node **head लेते हैं
 *         (Phase 0, खंड 8): उन्हें कॉलर का पॉइंटर बदलना होता है।
 *
 *   head पर insert      O(1)   new->next = head; head = new
 *   tail पर insert      O(n)   आख़िरी node तक चलें (tail पॉइंटर के साथ O(1), उदाहरण 05)
 *   स्थान पर insert     O(n)   node pos-1 तक चलें, फिर जोड़ें
 *   sorted में insert   O(n)   तब तक चलें जब तक अगला मान बड़ा न हो
 *
 *   10 के बाद 15 insert:
 *     [10]-->[20]        नया [15]
 *     चरण 1: new->next = prev->next     [15]-->[20]
 *     चरण 2: prev->next = new           [10]-->[15]-->[20]
 *   क्रम मायने रखता है: चरण 2 पहले करने से बाकी list खो जाती है।
 */

#include <assert.h>
#include "list_util.h"

void push_front(Node **head, int v)
{
    Node *n = new_node(v);
    n->next = *head;          /* नया node पुराने पहले node की ओर point करता है */
    *head = n;                /* कॉलर का head अब नए node की ओर point करता है */
}

void push_back(Node **head, int v)
{
    Node *n = new_node(v);
    if (*head == NULL) { *head = n; return; }      /* ख़ाली list: नया node ही head है */
    Node *cur = *head;
    while (cur->next) cur = cur->next;            /* आख़िरी node खोजें */
    cur->next = n;
}

/* ऐसे insert करें कि नया node index pos पर आए (0 = आगे)। pos ग़लत हो तो 0 लौटाएँ */
int insert_at(Node **head, int pos, int v)
{
    if (pos < 0) return 0;
    if (pos == 0) { push_front(head, v); return 1; }
    Node *prev = *head;
    for (int i = 0; prev && i < pos - 1; i++) prev = prev->next;   /* gap से पहले का node */
    if (!prev) return 0;                                          /* list बहुत छोटी */
    Node *n = new_node(v);
    n->next = prev->next;     /* चरण 1 */
    prev->next = n;           /* चरण 2 */
    return 1;
}

/* Pointer-to-pointer तरकीब: 'link' उस पॉइंटर की ओर point करता है जिसे हमें
   बदलना पड़ सकता है (पहले ख़ुद head, फिर किसी node का next field)। आगे insert करने
   के लिए कोई विशेष मामला नहीं! */
void insert_sorted(Node **head, int v)
{
    Node **link = head;
    while (*link && (*link)->data < v) link = &(*link)->next;
    Node *n = new_node(v);
    n->next = *link;
    *link = n;
}

int main(void)
{
    Node *h = NULL;
    push_back(&h, 20);         /* 20 */
    push_front(&h, 10);        /* 10 20 */
    push_back(&h, 40);         /* 10 20 40 */
    insert_at(&h, 2, 30);      /* 10 20 30 40 */
    insert_at(&h, 0, 5);       /* 5 10 20 30 40 */
    insert_at(&h, 5, 50);      /* 5 10 20 30 40 50 (अंत में) */
    assert(!insert_at(&h, 9, 99));
    print_list(h);
    int e1[] = {5, 10, 20, 30, 40, 50};
    assert(equals_array(h, e1, 6));
    free_list(&h);

    int vals[] = {7, 3, 9, 1, 5, 3};
    for (int i = 0; i < 6; i++) insert_sorted(&h, vals[i]);
    print_list(h);
    int e2[] = {1, 3, 3, 5, 7, 9};
    assert(equals_array(h, e2, 6));
    free_list(&h);
    return 0;
}
