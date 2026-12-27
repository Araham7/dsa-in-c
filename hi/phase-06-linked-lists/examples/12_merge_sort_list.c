/*
 * 12_merge_sort_list.c
 * --------------------
 * विषय : MERGE SORT से linked list sort करना - lists के लिए स्वाभाविक विकल्प:
 *   - random access नहीं चाहिए (quick sort और heap sort को चाहिए)
 *   - merging nodes दोबारा जोड़ती है, इसलिए O(n) buffer नहीं चाहिए
 *   - stable
 *
 *   sort(list):
 *     अगर 0 या 1 node: हो गया
 *     slow/fast पॉइंटर से आधा तोड़ें (पहला मध्य), link काटें
 *     दोनों आधे sort करें, उन्हें merge करें
 * O(n log n) समय, O(log n) recursion stack।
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
    Node *slow = head, *fast = head->next;        /* fast एक आगे शुरू -> slow = पहला मध्य */
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    Node *right = slow->next;
    slow->next = NULL;                            /* दो lists में काटें */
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
