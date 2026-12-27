/*
 * 02_insert_operations.c
 * ----------------------
 * বিষয় : Node insert করা। HEAD বদলাতে পারে এমন ফাংশন Node **head নেয়
 *         (Phase 0, অংশ 8): তাদের কলারের পয়েন্টার বদলাতে হয়।
 *
 *   head-এ insert       O(1)   new->next = head; head = new
 *   tail-এ insert       O(n)   শেষ node পর্যন্ত হাঁটো (tail পয়েন্টারে O(1), উদাহরণ 05)
 *   অবস্থানে insert     O(n)   node pos-1 পর্যন্ত হাঁটো, তারপর জোড়ো
 *   sorted-এ insert     O(n)   পরের মান বড় না হওয়া পর্যন্ত হাঁটো
 *
 *   10-এর পরে 15 insert:
 *     [10]-->[20]        নতুন [15]
 *     ধাপ 1: new->next = prev->next     [15]-->[20]
 *     ধাপ 2: prev->next = new           [10]-->[15]-->[20]
 *   ক্রম গুরুত্বপূর্ণ: ধাপ 2 আগে করলে বাকি list হারায়।
 */

#include <assert.h>
#include "list_util.h"

void push_front(Node **head, int v)
{
    Node *n = new_node(v);
    n->next = *head;          /* নতুন node পুরোনো প্রথম node-কে নির্দেশ করে */
    *head = n;                /* কলারের head এখন নতুন node-কে নির্দেশ করে */
}

void push_back(Node **head, int v)
{
    Node *n = new_node(v);
    if (*head == NULL) { *head = n; return; }      /* ফাঁকা list: নতুন node-ই head */
    Node *cur = *head;
    while (cur->next) cur = cur->next;            /* শেষ node খোঁজো */
    cur->next = n;
}

/* এমনভাবে insert করো যাতে নতুন node index pos-এ আসে (0 = সামনে)। pos অবৈধ হলে 0 ফেরত */
int insert_at(Node **head, int pos, int v)
{
    if (pos < 0) return 0;
    if (pos == 0) { push_front(head, v); return 1; }
    Node *prev = *head;
    for (int i = 0; prev && i < pos - 1; i++) prev = prev->next;   /* ফাঁকের আগের node */
    if (!prev) return 0;                                          /* list খুব ছোট */
    Node *n = new_node(v);
    n->next = prev->next;     /* ধাপ 1 */
    prev->next = n;           /* ধাপ 2 */
    return 1;
}

/* Pointer-to-pointer কৌশল: 'link' সেই পয়েন্টারকে নির্দেশ করে যা আমাদের
   বদলাতে হতে পারে (প্রথমে head নিজে, তারপর কোনো node-এর next field)। সামনে insert-এর
   জন্য বিশেষ ক্ষেত্র নেই! */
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
    insert_at(&h, 5, 50);      /* 5 10 20 30 40 50 (শেষে) */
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
