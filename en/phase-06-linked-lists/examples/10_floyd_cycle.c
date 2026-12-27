/*
 * 10_floyd_cycle.c
 * ----------------
 * Topic : Floyd's cycle detection - does the list loop back on itself?
 *
 *   1 -> 2 -> 3 -> 4 -> 5
 *             ^         |
 *             +---------+         (5->next = 3: cycle of length 3 starting at 3)
 *
 * 1. DETECT: slow +1, fast +2. If there is a cycle, fast laps slow and they MEET
 *    inside the cycle (fast gains 1 step per move). If fast hits NULL: no cycle.
 * 2. START: put one pointer back at head; move both by 1. They meet at the start
 *    of the cycle. Why: if the tail before the cycle has length a and they met
 *    b steps into the cycle (length c), then 2(a + b) = a + b + kc, so
 *    a = kc - b: walking a steps from the meeting point lands on the cycle start.
 * 3. LENGTH: from the meeting point, walk until you return: c steps.
 * O(n) time, O(1) memory (no visited array needed).
 */

#include <assert.h>
#include "list_util.h"

Node *meeting_point(Node *head)
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return slow;      /* cycle found */
    }
    return NULL;                            /* fast reached the end: no cycle */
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
        for (int start = -1; start < n; start++) {        /* start = -1: no cycle */
            int a[15];
            for (int i = 0; i < n; i++) a[i] = i;
            Node *h = from_array(a, n), *tail = h, *entry = NULL;
            while (tail->next) tail = tail->next;
            if (start >= 0) {
                entry = h;
                for (int i = 0; i < start; i++) entry = entry->next;
                tail->next = entry;                      /* create the cycle */
            }
            assert(cycle_start(h) == entry);
            assert(cycle_length(h) == (start >= 0 ? n - start : 0));
            tail->next = NULL;                           /* break it before freeing! */
            free_list(&h);
        }
    printf("Floyd verified for every list of 1..15 nodes and every cycle position\n");
    return 0;
}
