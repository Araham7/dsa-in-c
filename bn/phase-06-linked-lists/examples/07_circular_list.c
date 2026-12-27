/*
 * 07_circular_list.c
 * ------------------
 * বিষয় : Circular linked list - শেষ node আবার প্রথমটিকে নির্দেশ করে।
 *
 *        +--------------------------------+
 *        v                                |
 *      [1] --> [2] --> [3] --> [4] -------+
 *                               ^
 *                              tail   (tail->next-ই head!)
 *
 * শুধু TAIL পয়েন্টার রাখলে দুই প্রান্তে O(1) অ্যাক্সেস:
 *   head = tail->next
 *   সামনে insert: new->next = tail->next; tail->next = new
 *   পেছনে insert : একই, তারপর tail = new
 * শুরুতে ফিরলে traversal থামতে হবে (কোনো NULL নেই)।
 * ব্যবহার: round-robin scheduling, multiplayer পালা, Josephus সমস্যা।
 */

#include <assert.h>
#include "list_util.h"

void cpush_front(Node **tail, int v)
{
    Node *n = new_node(v);
    if (!*tail) { n->next = n; *tail = n; return; }     /* একক node নিজেকে নির্দেশ করে */
    n->next = (*tail)->next;
    (*tail)->next = n;
}

void cpush_back(Node **tail, int v)
{
    cpush_front(tail, v);
    *tail = (*tail)->next;                              /* নতুন সামনেরটা tail হয় */
}

int clength(const Node *tail)
{
    if (!tail) return 0;
    int n = 0;
    const Node *c = tail->next;
    do { n++; c = c->next; } while (c != tail->next);   /* head-এ ফিরলে থামো */
    return n;
}

void cprint(const Node *tail)
{
    if (!tail) { printf("(empty)\n"); return; }
    const Node *c = tail->next;
    do { printf("%d ", c->data); c = c->next; } while (c != tail->next);
    printf("(back to %d)\n", tail->next->data);
}

/* NOTE: নাম cfree() নয় - glibc-তে ওই নামে একটি পুরোনো library ফাংশন আগেই আছে,
   আর তা আবার ব্যবহার করলে valgrind-এর মতো tool বিভ্রান্ত হয়। Library-র নাম এড়াও! */
void circular_free(Node **tail)
{
    if (!*tail) return;
    Node *head = (*tail)->next;
    (*tail)->next = NULL;                               /* বৃত্ত ভাঙো, তারপর সাধারণভাবে free করো */
    free_list(&head);
    *tail = NULL;
}

/* Josephus: বৃত্তে n জন, প্রতি k-তম সরানো হয়; শেষে কে? (1-based) */
int josephus(int n, int k)
{
    Node *tail = NULL;
    for (int i = 1; i <= n; i++) cpush_back(&tail, i);
    Node *prev = tail;                                  /* বর্তমান ব্যক্তির আগের node */
    while (prev->next != prev) {                        /* একাধিক বাকি */
        for (int s = 1; s < k; s++) prev = prev->next;  /* k-1 ধাপ চলো */
        Node *out = prev->next;
        prev->next = out->next;                         /* k-তম সরাও */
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
