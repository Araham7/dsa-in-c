/* সমস্যা 29: List k ঘর ডানে rotate করো (k দৈর্ঘ্য ছাড়াতে পারে)।
 *   [1,2,3,4,5], k = 2 -> [4,5,1,2,3]
 * দৈর্ঘ্য n আর tail খোঁজো; circular করো (tail->next = head); tail থেকে
 * n - k%n ধাপ হাঁটো; সেখানে কাটো।
 */
#include <assert.h>
#include "list_util.h"

Node *rotate_right(Node *head, long long k)
{
    if (!head || !head->next) return head;
    int n = 1;
    Node *tail = head;
    while (tail->next) { tail = tail->next; n++; }
    k %= n;
    if (k == 0) return head;
    tail->next = head;                      /* বৃত্ত */
    Node *new_tail = tail;
    for (long long i = 0; i < n - k; i++) new_tail = new_tail->next;
    Node *new_head = new_tail->next;
    new_tail->next = NULL;                  /* কাটো */
    return new_head;
}

int main(void)
{
    int a[30], w[30];
    for (int n = 0; n <= 30; n++)
        for (long long k = 0; k <= 65; k += 1) {
            for (int i = 0; i < n; i++) a[i] = i;
            for (int i = 0; i < n; i++) w[(i + k) % n] = a[i];
            Node *h = rotate_right(from_array(a, n), k);
            assert(equals_array(h, w, n));
            free_list(&h);
        }
    Node *h = from_array(a, 5);
    h = rotate_right(h, 2000000000000LL);   /* বিশাল k: শুধু k % n গুরুত্বপূর্ণ */
    free_list(&h);
    printf("p29 OK\n");
    return 0;
}
