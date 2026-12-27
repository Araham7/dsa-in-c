/*
 * 12_merge_sort_list.c
 * --------------------
 * Topic : MERGE SORT se linked list sort karna - lists ke liye swaabhaavik vikalp:
 *   - random access nahi chahiye (quick sort aur heap sort ko chahiye)
 *   - merging nodes dobara jodti hai, isliye O(n) buffer nahi chahiye
 *   - stable
 *
 *   sort(list):
 *     agar 0 ya 1 node: ho gaya
 *     slow/fast pointers se aadha todo (PEHLA beech), link kaato
 *     dono aadhe sort karo, unhe merge karo
 * O(n log n) time, O(log n) recursion stack.
 */

#include <assert.h>
#include "list_util.h"

static Node *merge(Node *a, Node *b)
{
    Node d = {0, NULL}, *t = &d;
    while (a && b) {
        if (a->data <= b->data) { t->next = a; a = a->next; } else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return d.next;
}

Node *merge_sort(Node *head)
{
    if (!head || !head->next) return head;
    Node *slow = head, *fast = head->next;        /* fast ek aage shuru -> slow = pehla beech */
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    Node *right = slow->next;
    slow->next = NULL;                            /* do lists mein kaato */
    return merge(merge_sort(head), merge_sort(right));
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    int a[2000], s[2000];
    for (int t = 0; t < 200; t++) {
        int n = rnd(0, 2000);
        for (int i = 0; i < n; i++) s[i] = a[i] = rnd(-100, 100);
        qsort(s, n, sizeof(int), cmp);
        Node *h = merge_sort(from_array(a, n));
        assert(equals_array(h, s, n));
        free_list(&h);
    }
    int d[] = {4, 2, 1, 3};
    Node *h = merge_sort(from_array(d, 4));
    print_list(h);
    free_list(&h);
    return 0;
}
