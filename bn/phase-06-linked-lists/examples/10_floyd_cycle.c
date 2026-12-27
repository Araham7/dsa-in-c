/*
 * 10_floyd_cycle.c
 * ----------------
 * বিষয় : Floyd-এর cycle detection - list কি নিজের ওপর loop করে?
 *
 *   1 -> 2 -> 3 -> 4 -> 5
 *             ^         |
 *             +---------+         (5->next = 3: 3 থেকে শুরু দৈর্ঘ্য 3-এর cycle)
 *
 * 1. DETECT: slow +1, fast +2। cycle থাকলে fast slow-কে lap করে আর তারা cycle-এর
 *    ভেতরে মেলে (fast প্রতি চালে 1 ধাপ এগোয়)। fast NULL-এ পৌঁছালে: cycle নেই।
 * 2. START: একটি পয়েন্টার আবার head-এ রাখো; দুটোকে 1 করে সরাও। তারা cycle-এর
 *    শুরুতে মেলে। কেন: cycle-এর আগের লেজের দৈর্ঘ্য a আর তারা
 *    cycle-এ (দৈর্ঘ্য c) b ধাপ ভেতরে মিললে 2(a + b) = a + b + kc, তাই
 *    a = kc - b: মিলনবিন্দু থেকে a ধাপ হাঁটলে cycle-এর শুরুতে পৌঁছায়।
 * 3. LENGTH: মিলনবিন্দু থেকে ফেরা পর্যন্ত হাঁটো: c ধাপ।
 * O(n) সময়, O(1) মেমরি (visited অ্যারে লাগে না)।
 */

#include <assert.h>
#include "list_util.h"

Node *meeting_point(Node *head)
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return slow;      /* cycle পাওয়া গেছে */
    }
    return NULL;                            /* fast শেষে পৌঁছেছে: cycle নেই */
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
        for (int start = -1; start < n; start++) {        /* start = -1: cycle নেই */
            int a[15];
            for (int i = 0; i < n; i++) a[i] = i;
            Node *h = from_array(a, n), *tail = h, *entry = NULL;
            while (tail->next) tail = tail->next;
            if (start >= 0) {
                entry = h;
                for (int i = 0; i < start; i++) entry = entry->next;
                tail->next = entry;                      /* cycle বানাও */
            }
            assert(cycle_start(h) == entry);
            assert(cycle_length(h) == (start >= 0 ? n - start : 0));
            tail->next = NULL;                           /* free-এর আগে এটা ভাঙো! */
            free_list(&h);
        }
    printf("Floyd verified for every list of 1..15 nodes and every cycle position\n");
    return 0;
}
