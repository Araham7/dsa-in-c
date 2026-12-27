/* সমস্যা 08: COMPLETE binary tree-এর node O(n)-এর চেয়ে দ্রুত গোনো।
 * একটি node-এ সবচেয়ে বাঁয়ের depth আর সবচেয়ে ডানের depth মাপো (শুধু edge ধরে
 * হেঁটে, O(log n))। সমান হলে subtree PERFECT: 2^h - 1টি node,
 * ভেতরে দেখার দরকার নেই। নইলে দুটি child-এ recurse করো; তাদের একটি
 * সবসময় perfect, তাই recursion শুধু একটি path অনুসরণ করে।  O(log^2 n)।
 * প্রতিটি আকার 0..1100-এর complete tree-তে O(n) count দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

int count_complete(const Node *t)
{
    if (!t) return 0;
    int hl = 0, hr = 0;
    for (const Node *p = t; p; p = p->left) hl++;
    for (const Node *p = t; p; p = p->right) hr++;
    if (hl == hr) return (1 << hl) - 1;                /* perfect tree */
    return 1 + count_complete(t->left) + count_complete(t->right);
}

int main(void)
{
    int *a = malloc(1100 * sizeof(int));
    for (int i = 0; i < 1100; i++) a[i] = i;
    for (int n = 0; n <= 1100; n++) {                  /* প্রথম n-টি level-order slot, কোনো ফাঁক নেই = complete */
        Node *t = tree_from_level(a, n);
        assert(count_complete(t) == n && tree_size(t) == n);
        tree_free(t);
    }
    free(a);
    printf("p08 OK\n");
    return 0;
}
