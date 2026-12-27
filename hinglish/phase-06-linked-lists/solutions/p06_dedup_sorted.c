/* Problem 06: (a) Sorted list: duplicates hatao taaki har value ek baar aaye.
 *                 [1,1,2,3,3] -> [1,2,3]
 *             (b) Sorted list: woh SAARE nodes hatao jinki value dohraayi gayi hai.
 *                 [1,2,3,3,4,4,5] -> [1,2,5]   (dummy chahiye: head ja sakta hai)
 */
#include <assert.h>
#include <stdlib.h>
#include "list_util.h"

void dedup(Node *head)
{
    for (Node *cur = head; cur && cur->next; ) {
        if (cur->next->data == cur->data) { Node *t = cur->next; cur->next = t->next; free(t); }
        else cur = cur->next;
    }
}

Node *remove_duplicated(Node *head)
{
    Node dummy = {0, head}, *prev = &dummy;
    while (prev->next) {
        Node *cur = prev->next;
        if (cur->next && cur->next->data == cur->data) {
            int v = cur->data;
            while (prev->next && prev->next->data == v) {     /* poora run chhodo */
                Node *t = prev->next; prev->next = t->next; free(t);
            }
        } else prev = cur;
    }
    return dummy.next;
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    int a[80], e1[80], e2[80];
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 80), k1 = 0, k2 = 0;
        for (int i = 0; i < n; i++) a[i] = rnd(0, 20);
        qsort(a, n, sizeof(int), cmp);
        for (int i = 0; i < n; i++) {
            if (i == 0 || a[i] != a[i - 1]) e1[k1++] = a[i];
            int dup = (i > 0 && a[i] == a[i - 1]) || (i + 1 < n && a[i] == a[i + 1]);
            if (!dup) e2[k2++] = a[i];
        }
        Node *h = from_array(a, n);
        dedup(h);
        assert(equals_array(h, e1, k1));
        free_list(&h);
        h = remove_duplicated(from_array(a, n));
        assert(equals_array(h, e2, k2));
        free_list(&h);
    }
    printf("p06 OK\n");
    return 0;
}
