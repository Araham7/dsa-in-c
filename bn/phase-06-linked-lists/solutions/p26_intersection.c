/* সমস্যা 26: দুটি list একটি ভাগ করা লেজে MERGE হতে পারে (Y আকার)। প্রথম
 *             ভাগ করা node ফেরত দাও, বা NULL।
 *   A: a1 -> a2 \
 *                c1 -> c2 -> c3
 *   B: b1 -> b2 -> b3 /
 * কৌশল: পয়েন্টার pa-কে A তারপর B-তে চালাও, pb-কে B তারপর A-তে। দুটোই
 * lenA + lenB পার হয়, তাই junction-এ একসাথে পৌঁছায় (বা দুটোই NULL)।
 * O(n + m), O(1) জায়গা।
 */
#include <assert.h>
#include "list_util.h"

Node *intersection(Node *a, Node *b)
{
    Node *pa = a, *pb = b;
    while (pa != pb) {
        pa = pa ? pa->next : b;
        pb = pb ? pb->next : a;
    }
    return pa;
}

int main(void)
{
    int v[60];
    for (int i = 0; i < 60; i++) v[i] = i;
    for (int t = 0; t < 500; t++) {
        int la = rnd(0, 20), lb = rnd(0, 20), lc = rnd(0, 20);
        Node *A = from_array(v, la), *B = from_array(v + 20, lb), *C = from_array(v + 40, lc);
        Node *ta = A, *tb = B;
        if (ta) { while (ta->next) ta = ta->next; ta->next = C; } else A = C;
        if (tb) { while (tb->next) tb = tb->next; tb->next = C; } else B = C;
        assert(intersection(A, B) == C);
        if (ta) ta->next = NULL;                 /* free-এর আগে ভাগ করা অংশ বিচ্ছিন্ন করো */
        if (tb) tb->next = NULL;
        if (A != C) free_list(&A);
        if (B != C) free_list(&B);
        free_list(&C);
    }
    printf("p26 OK\n");
    return 0;
}
