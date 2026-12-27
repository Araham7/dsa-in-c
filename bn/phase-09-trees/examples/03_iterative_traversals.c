/* উদাহরণ 03: Recursion ছাড়া traversal।
 *   - explicit stack-সহ in-order: যতদূর পারো left-এ যাও, pop, visit, right-এ যাও
 *   - stack-সহ pre-order: pop, visit, RIGHT তারপর LEFT push (left আগে বেরোয়)
 *   - একটি stack + "last visited" pointer-সহ post-order
 *   - Morris in-order: tree সাময়িকভাবে thread করে O(1) বাড়তি মেমরি
 *     (in-order predecessor-এর right pointer বর্তমান node-এর দিকে নির্দেশ করাও)
 * কেন: 1,000,000-node chain-এ recursion call stack overflow করে (Phase 4);
 * embedded system-এ প্রায়ই মাত্র কয়েক KB stack।
 * প্রতিটি random tree-তে recursive সংস্করণের সাথে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/tree_util.h"

/* node pointer-এর বাড়ন্ত stack (এর আকার ঠিক করতে recursive tree_size()
 * call করা যাবে না - গভীর chain-এ ঠিক সেই recursion-ই crash করে) */
typedef struct { Node **a; int top, cap; } PStack;
static void ps_push(PStack *s, Node *p) { if (s->top == s->cap) { s->cap = s->cap ? 2 * s->cap : 64; s->a = realloc(s->a, s->cap * sizeof(Node *)); } s->a[s->top++] = p; }

int inorder_iter(Node *t, int *out)
{
    PStack st = {NULL, 0, 0};
    int k = 0;
    Node *cur = t;
    while (cur || st.top) {
        while (cur) { ps_push(&st, cur); cur = cur->left; }   /* নিচে-বাঁয়ে সরো */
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
        if (p->right) ps_push(&st, p->right);         /* আগে right, যাতে left আগে pop হয় */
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
        if (p->right && p->right != last) cur = p->right;   /* right subtree এখনো হয়নি */
        else { out[k++] = p->val; last = p; st.top--; }    /* দুটি child শেষ: visit */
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
        Node *pre = cur->left;                        /* in-order predecessor = left subtree-র সবচেয়ে ডানের */
        while (pre->right && pre->right != cur) pre = pre->right;
        if (!pre->right) { pre->right = cur; cur = cur->left; }   /* thread বানাও, left-এ যাও */
        else { pre->right = NULL; out[k++] = cur->val; cur = cur->right; }   /* thread ব্যবহৃত: সরাও */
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
        pre_rec(t, before);                            /* যাচাই করতে Morris tree আগের মতো ফেরায় কি না */
        int k = tree_inorder(t, a);
        assert(inorder_iter(t, b) == k); for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        assert(morris_inorder(t, b) == k); for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        k = pre_rec(t, a);  assert(preorder_iter(t, b) == k);  for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        k = post_rec(t, a); assert(postorder_iter(t, b) == k); for (int i = 0; i < k; i++) assert(a[i] == b[i]);
        pre_rec(t, b);                                 /* আগের মতো pre-order => একই tree */
        for (int i = 0; i < n; i++) assert(b[i] == before[i]);
        tree_free(t);
    }
    /* গভীর chain: recursion depth 200000 crash করতে পারে; iterative সংস্করণের কিছু যায় আসে না */
    Node *chain = NULL, *tail = NULL;
    for (int i = 0; i < 200000; i++) { Node *n = new_node(i); if (!chain) chain = n; else tail->right = n; tail = n; }
    int *o = malloc(200000 * sizeof(int));
    assert(inorder_iter(chain, o) == 200000 && o[199999] == 199999);
    assert(morris_inorder(chain, o) == 200000);
    free(o);
    for (Node *p = chain, *nx; p; p = nx) { nx = p->right; free(p); }   /* free-ও iterative */
    printf("iterative traversals OK\n");
    return 0;
}
