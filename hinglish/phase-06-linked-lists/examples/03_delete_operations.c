/*
 * 03_delete_operations.c
 * ----------------------
 * Topic : Memory leak kiye ya zanjeer tode BINA nodes delete karna.
 *
 *   prev ke baad wala node delete karo:
 *     victim = prev->next
 *     prev->next = victim->next     (use chhodkar aage)
 *     free(victim)                  (sirf tab jab victim->next ki zaroorat na rahe)
 *
 *   [10]-->[20]-->[30]     20 delete:   [10]------->[30]      free([20])
 *
 * HEAD delete karna special case hai: caller ka head pointer badalna chahiye,
 * isliye ye functions Node **head lete hain.
 */

#include <assert.h>
#include "list_util.h"

int pop_front(Node **head, int *out)
{
    if (!*head) return 0;                 /* khaali */
    Node *victim = *head;
    *head = victim->next;
    if (out) *out = victim->data;
    free(victim);
    return 1;
}

int pop_back(Node **head, int *out)
{
    if (!*head) return 0;
    if (!(*head)->next) return pop_front(head, out);    /* sirf ek node */
    Node *cur = *head;
    while (cur->next->next) cur = cur->next;            /* aakhri se pehle wale par ruko */
    if (out) *out = cur->next->data;
    free(cur->next);
    cur->next = NULL;
    return 1;
}

/* value v wala PEHLA node delete karo (prev pointer wala classic version) */
int delete_value(Node **head, int v)
{
    Node *prev = NULL, *cur = *head;
    while (cur && cur->data != v) { prev = cur; cur = cur->next; }
    if (!cur) return 0;                  /* nahi mila */
    if (prev) prev->next = cur->next;    /* beech ya aakhir */
    else *head = cur->next;              /* woh head tha */
    free(cur);
    return 1;
}

/* value v wale SAARE nodes delete karo - pointer-to-pointer version: koi prev nahi, koi special case nahi */
int delete_all(Node **head, int v)
{
    int removed = 0;
    Node **link = head;
    while (*link) {
        if ((*link)->data == v) {
            Node *victim = *link;
            *link = victim->next;        /* jo bhi victim ki taraf point karta tha ab use chhodkar aage */
            free(victim);
            removed++;
        } else {
            link = &(*link)->next;
        }
    }
    return removed;
}

/* index pos (0-based) wala node delete karo; aisa node na ho to 0 return */
int delete_at(Node **head, int pos)
{
    if (pos < 0) return 0;
    Node **link = head;
    for (int i = 0; i < pos && *link; i++) link = &(*link)->next;   /* link -> node pos ka pointer */
    if (!*link) return 0;                /* list pos + 1 se chhoti */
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
