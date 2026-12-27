/* प्रश्न 13: Binary tree को IN PLACE एक "linked list" में flatten करें जो
 *             pre-order का पालन करे, right pointers इस्तेमाल करके (सभी left pointers NULL)।
 *       1                1 - 2 - 3 - 4 - 5 - 6   (->right के साथ)
 *      / \
 *     2   5
 *    / \   \
 *   3   4   6
 * O(1) अतिरिक्त मेमोरी (Morris जैसा): left child वाले हर node के लिए,
 * left subtree का सबसे दाएँ node खोजें, right subtree वहाँ लटकाएँ,
 * left subtree को right पर ले जाएँ, left साफ़ करें, दाईं ओर आगे बढ़ें।
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

void flatten(Node *t)
{
    for (Node *cur = t; cur; cur = cur->right) {
        if (!cur->left) continue;
        Node *pre = cur->left;
        while (pre->right) pre = pre->right;           /* pre-order में left subtree का आख़िरी node */
        pre->right = cur->right;
        cur->right = cur->left;
        cur->left = NULL;
    }
}

static int pre_rec(const Node *t, int *o) { if (!t) return 0; o[0] = t->val; int k = 1 + pre_rec(t->left, o + 1); return k + pre_rec(t->right, o + k); }

int main(void)
{
    int x[400];
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 300);
        Node *r = random_tree(n, 0, 999);
        pre_rec(r, x);
        flatten(r);
        int i = 0;
        for (Node *p = r; p; p = p->right) { assert(!p->left && p->val == x[i]); i++; }
        assert(i == n);
        for (Node *p = r, *nx; p; p = nx) { nx = p->right; free(p); }   /* अब यह एक list है */
    }
    printf("p13 OK\n");
    return 0;
}
