/*
 * 03_delete_operations.c
 * ----------------------
 * বিষয় : memory leak বা শিকল না ভেঙে node delete করা।
 *
 *   prev-এর পরের node delete করো:
 *     victim = prev->next
 *     prev->next = victim->next     (তাকে ডিঙিয়ে)
 *     free(victim)                  (শুধু victim->next আর না লাগলে)
 *
 *   [10]-->[20]-->[30]     20 delete:   [10]------->[30]      free([20])
 *
 * HEAD delete বিশেষ ক্ষেত্র: কলারের head পয়েন্টার বদলাতে হবে,
 * তাই এই ফাংশনগুলো Node **head নেয়।
 */

#include <assert.h>
#include "list_util.h"

int pop_front(Node **head, int *out)
{
    if (!*head) return 0;                 /* ফাঁকা */
    Node *victim = *head;
    *head = victim->next;
    if (out) *out = victim->data;
    free(victim);
    return 1;
}

int pop_back(Node **head, int *out)
{
    if (!*head) return 0;
    if (!(*head)->next) return pop_front(head, out);    /* শুধু একটি node */
    Node *cur = *head;
    while (cur->next->next) cur = cur->next;            /* শেষের আগেরটায় থামো */
    if (out) *out = cur->next->data;
    free(cur->next);
    cur->next = NULL;
    return 1;
}

/* মান v-এর প্রথম node delete করো (prev পয়েন্টারওয়ালা চিরাচরিত সংস্করণ) */
int delete_value(Node **head, int v)
{
    Node *prev = NULL, *cur = *head;
    while (cur && cur->data != v) { prev = cur; cur = cur->next; }
    if (!cur) return 0;                  /* পাওয়া যায়নি */
    if (prev) prev->next = cur->next;    /* মাঝে বা শেষে */
    else *head = cur->next;              /* এটা head ছিল */
    free(cur);
    return 1;
}

/* মান v-এর সব node delete করো - pointer-to-pointer সংস্করণ: prev নেই, বিশেষ ক্ষেত্র নেই */
int delete_all(Node **head, int v)
{
    int removed = 0;
    Node **link = head;
    while (*link) {
        if ((*link)->data == v) {
            Node *victim = *link;
            *link = victim->next;        /* যে victim-কে নির্দেশ করত সে এখন তাকে ডিঙিয়ে যায় */
            free(victim);
            removed++;
        } else {
            link = &(*link)->next;
        }
    }
    return removed;
}

/* index pos (0-based)-এর node delete করো; এমন node না থাকলে 0 ফেরত */
int delete_at(Node **head, int pos)
{
    if (pos < 0) return 0;
    Node **link = head;
    for (int i = 0; i < pos && *link; i++) link = &(*link)->next;   /* link -> node pos-এর পয়েন্টার */
    if (!*link) return 0;                /* list pos + 1-এর চেয়ে ছোট */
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
