/* Example 03: Traversals WITHOUT recursion.
 *   - in-order with an explicit stack: go left as far as possible, pop, visit, go right
 *   - pre-order with a stack: pop, visit, push RIGHT then LEFT (left comes out first)
 *   - post-order with ONE stack + "last visited" pointer
 *   - Morris in-order: O(1) extra memory by temporarily threading the tree
 *     (make the in-order predecessor's right pointer point back to the current node)
 * Why: recursion on a 1,000,000-node chain overflows the call stack (Phase 4);
 * embedded systems often have only a few KB of stack.
 * Each is checked against the recursive version on random trees.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/tree_util.h"

/* a growable stack of node pointers (we must NOT call the recursive tree_size()
 * to size it - on a deep chain that recursion is exactly what crashes) */
typedef struct { Node **a; int top, cap; } PStack;
static void ps_push(PStack *s, Node *p) { if (s->top == s->cap) { s->cap = s->cap ? 2 * s->cap : 64; s->a = realloc(s->a, s->cap * sizeof(Node *)); } s->a[s->top++] = p; }

int inorder_iter(Node *t, int *out)
{
    PStack st = {NULL, 0, 0};
    int k = 0;
    Node *cur = t;
    while (cur || st.top) {
        while (cur) { ps_push(&st, cur); cur = cur->left; }   /* slide down-left */
        cur = st.a[--st.top];
        out[k++] = cur->val;
        cur = cur->right;
    }
    free(st.a);
    return k;
}

int preorder_iter(Node *t, int *out)
{
    if (!t) return 0;
    PStack st = {NULL, 0, 0};
    int k = 0;
    ps_push(&st, t);
    while (st.top) {
        Node *p = st.a[--st.top];
        out[k++] = p->val;
        if (p->right) ps_push(&st, p->right);         /* right first, so left is popped first */
        if (p->left) ps_push(&st, p->left);
    }
    free(st.a);
    return k;
}

int postorder_iter(Node *t, int *out)
{
    PStack st = {NULL, 0, 0};
    int k = 0;
    Node *cur = t, *last = NULL;
    while (cur || st.top) {
        while (cur) { ps_push(&st, cur); cur = cur->left; }
        Node *p = st.a[st.top - 1];
        if (p->right && p->right != last) cur = p->right;   /* right subtree not done yet */
        else { out[k++] = p->val; last = p; st.top--; }    /* both children done: visit */
    }
    free(st.a);
    return k;
}

int morris_inorder(Node *t, int *out)
{
    int k = 0;
    Node *cur = t;
    while (cur) {
        if (!cur->left) { out[k++] = cur->val; cur = cur->right; continue; }
        Node *pre = cur->left;                        /* in-order predecessor = rightmost of left subtree */
        while (pre->right && pre->right != cur) pre = pre->right;
        if (!pre->right) { pre->right = cur; cur = cur->left; }   /* make a thread, go left */
        else { pre->right = NULL; out[k++] = cur->val; cur = cur->right; }   /* thread used: remove it */
    }
    return k;
}

static int pre_rec(const Node *t, int *o) { if (!t) return 0; o[0] = t->val; int k = 1 + pre_rec(t->left, o + 1); return k + pre_rec(t->right, o + k); }
static int post_rec(const Node *t, int *o) { if (!t) return 0; int k = post_rec(t->left, o); k += post_rec(t->right, o + k); o[k] = t->val; return k + 1; }

int main(void)
{
    int a[600], b[600];
    for (int it = 0; it < 300; it++) {
        int n = rnd(0, 500);
        Node *t = random_tree(n, 0, 99);
        int before[600];
        pre_rec(t, before);                            /* to check that Morris restores the tree */
        int k = tree_inorder(t, a);
        assert(inorder_iter(t, b) == k); for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        assert(morris_inorder(t, b) == k); for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        k = pre_rec(t, a);  assert(preorder_iter(t, b) == k);  for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        k = post_rec(t, a); assert(postorder_iter(t, b) == k); for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        pre_rec(t, b);                                 /* same pre-order as before => same tree */
        for (int i = 0; i < n; i++) assert(b[i] == before[i]);
        tree_free(t);
    }
    /* a deep chain: recursion depth 200000 might crash; the iterative versions don't care */
    Node *chain = NULL, *tail = NULL;
    for (int i = 0; i < 200000; i++) { Node *n = new_node(i); if (!chain) chain = n; else tail->right = n; tail = n; }
    int *o = malloc(200000 * sizeof(int));
    assert(inorder_iter(chain, o) == 200000 && o[199999] == 199999);
    assert(morris_inorder(chain, o) == 200000);
    free(o);
    for (Node *p = chain, *nx; p; p = nx) { nx = p->right; free(p); }   /* iterative free too */
    printf("iterative traversals OK\n");
    return 0;
}
