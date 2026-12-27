/* Problem 22: Linked list ko O(n log n) mein sort karo. BOTTOM-UP merge sort, jo
 *             O(1) extra space use karta hai (koi recursion stack nahi):
 *   size = 1, 2, 4, ... ke liye:
 *     list par chalo, 'size' nodes ke do runs kaato, unhe merge karo, result mein
 *     jodo, baaki ke saath jaari rakho.
 */
#include <assert.h>
#include <stdlib.h>
#include "list_util.h"

/* h ke pehle n nodes kaato; jo bacha uska head return karo */
static Node *split(Node *h, int n)
{
    for (int i = 1; h && i < n; i++) h = h->next;
    if (!h) return NULL;
    Node *rest = h->next;
    h->next = NULL;
    return rest;
}

/* a aur b merge karo, 'tail' ke baad jodo, naya tail return karo */
static Node *merge_into(Node *a, Node *b, Node *tail)
{
    while (a && b) {
        if (a->data <= b->data) { tail->next = a; a = a->next; }
        else { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    while (tail->next) tail = tail->next;
    return tail;
}

Node *sort_list(Node *head)
{
    int n = 0;
    for (Node *c = head; c; c = c->next) n++;
    Node dummy = {0, head};
    for (int size = 1; size < n; size *= 2) {
        Node *cur = dummy.next, *tail = &dummy;
        while (cur) {
            Node *left = cur;
            Node *right = split(left, size);
            cur = split(right, size);
            tail = merge_into(left, right, tail);
        }
    }
    return dummy.next;
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    int a[3000];
    for (int t = 0; t < 200; t++) {
        int n = rnd(0, 3000);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000, 1000);
        Node *h = sort_list(from_array(a, n));
        qsort(a, n, sizeof(int), cmp);
        assert(equals_array(h, a, n));
        free_list(&h);
    }
    printf("p22 OK\n");
    return 0;
}
