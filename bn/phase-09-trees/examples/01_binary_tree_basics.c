/* উদাহরণ 01: C-তে binary tree - node, একটি বানানো, আর মৌলিক
 *             recursive পরিমাপ: size, height, leaves, sum, max, একটি মানের depth।
 *
 *            1                  root = 1 (no parent)
 *          /   \                leaves = 4, 5, 6 (no children)
 *         2     3               height = 3 levels (counting nodes)
 *        / \     \              size = 6
 *       4   5     6
 *
 * প্রতিটি recursive tree function-এর একই আকার:
 *     if (t == NULL) return <answer for an empty tree>;
 *     combine( answer(left), answer(right), t->val )
 * বাস্তব জীবন: বংশতালিকা / কোম্পানির org chart - "CEO-কে কতজন report করে"
 * = 1 + (প্রতিটি direct report-এর অধীনের লোক)।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/tree_util.h"

int count_leaves(const Node *t)
{
    if (!t) return 0;
    if (!t->left && !t->right) return 1;               /* একটি leaf */
    return count_leaves(t->left) + count_leaves(t->right);
}
long long tree_sum(const Node *t) { return t ? t->val + tree_sum(t->left) + tree_sum(t->right) : 0; }
int tree_max(const Node *t)                             /* ধরে নেয় t != NULL */
{
    int m = t->val;
    if (t->left)  { int a = tree_max(t->left);  if (a > m) m = a; }
    if (t->right) { int b = tree_max(t->right); if (b > m) m = b; }
    return m;
}
int depth_of(const Node *t, int v, int d)               /* মান v-এর প্রথম node-এর depth (root = 0), না থাকলে -1 */
{
    if (!t) return -1;
    if (t->val == v) return d;
    int x = depth_of(t->left, v, d + 1);
    return x >= 0 ? x : depth_of(t->right, v, d + 1);
}

int main(void)
{
    /* হাতে বানাও */
    Node *root = new_node(1);
    root->left = new_node(2);
    root->right = new_node(3);
    root->left->left = new_node(4);
    root->left->right = new_node(5);
    root->right->right = new_node(6);

    tree_print(root);
    printf("size=%d height=%d leaves=%d sum=%lld max=%d depth(5)=%d\n",
           tree_size(root), tree_height(root), count_leaves(root), tree_sum(root), tree_max(root), depth_of(root, 5, 0));
    assert(tree_size(root) == 6 && tree_height(root) == 3 && count_leaves(root) == 3);
    assert(tree_sum(root) == 21 && tree_max(root) == 6 && depth_of(root, 5, 0) == 2 && depth_of(root, 9, 0) == -1);

    /* level-order অ্যারে থেকে একই tree (LeetCode style), NIL = child নেই */
    int a[] = {1, 2, 3, 4, 5, NIL, 6};
    Node *same = tree_from_level(a, 7);
    assert(tree_equal(root, same));
    tree_free(root);
    tree_free(same);

    /* চরম আকার: n node -> height log2(n)+1 আর n-এর মধ্যে */
    Node *chain = NULL;
    for (int i = 0; i < 10; i++) chain = bst_insert_plain(chain, i);   /* sorted input -> একটি "linked list" */
    printf("10 sorted inserts into a plain BST -> height %d (a chain!)\n", tree_height(chain));
    assert(tree_height(chain) == 10);
    tree_free(chain);
    return 0;
}
