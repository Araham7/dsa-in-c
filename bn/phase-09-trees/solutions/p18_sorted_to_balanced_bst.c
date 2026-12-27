/* সমস্যা 18: (a) Sorted অ্যারে -> height-balanced BST: মাঝের উপাদান
 *                 root, দুই অর্ধেকে recurse।  O(n)।
 *             (b) Sorted LINKED LIST -> অ্যারেতে copy না করে O(n)-এ balanced BST:
 *                 IN-ORDER-এ বানাও - left half বানাতে recurse
 *                 (যা list node খরচ করে), বর্তমান list node-কে
 *                 root নাও, তারপর right half বানাও।
 * যেকোনো BST REBALANCE করতেও: অ্যারেতে in-order, তারপর (a)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

Node *from_sorted_array(const int *a, int lo, int hi)
{
    if (lo > hi) return NULL;
    int mid = lo + (hi - lo) / 2;
    Node *t = new_node(a[mid]);
    t->left = from_sorted_array(a, lo, mid - 1);
    t->right = from_sorted_array(a, mid + 1, hi);
    return t;
}

typedef struct L { int val; struct L *next; } L;
static L *cur;
static Node *build_inorder(int n)                      /* পরের n-টি list node থেকে BST বানাও */
{
    if (n <= 0) return NULL;
    Node *left = build_inorder(n / 2);
    Node *t = new_node(cur->val);
    cur = cur->next;
    t->left = left;
    t->right = build_inorder(n - n / 2 - 1);
    return t;
}
Node *from_sorted_list(L *head, int n) { cur = head; return build_inorder(n); }

static int balanced(const Node *t) { if (!t) return 1; int d = tree_height(t->left) - tree_height(t->right); return d >= -1 && d <= 1 && balanced(t->left) && balanced(t->right); }

int main(void)
{
    int a[1100], b[1100];
    for (int n = 0; n <= 1000; n += 1 + n / 10) {
        for (int i = 0; i < n; i++) a[i] = 3 * i - 50;
        Node *t = from_sorted_array(a, 0, n - 1);
        assert(tree_inorder(t, b) == n && balanced(t));
        for (int i = 0; i < n; i++) assert(b[i] == a[i]);
        int h = 0; while ((1 << h) <= n) h++;          /* ন্যূনতম সম্ভাব্য height = floor(log2 n) + 1 */
        assert(tree_height(t) == h);
        tree_free(t);

        L *nodes = malloc((n + 1) * sizeof(L));
        for (int i = 0; i < n; i++) { nodes[i].val = a[i]; nodes[i].next = i + 1 < n ? &nodes[i + 1] : NULL; }
        t = from_sorted_list(n ? nodes : NULL, n);
        assert(tree_inorder(t, b) == n && balanced(t) && tree_height(t) == h);
        for (int i = 0; i < n; i++) assert(b[i] == a[i]);
        tree_free(t);
        free(nodes);
    }
    printf("p18 OK\n");
    return 0;
}
