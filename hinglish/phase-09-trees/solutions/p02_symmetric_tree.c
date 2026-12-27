/* Problem 02: Kya binary tree apna hi MIRROR hai (centre ke aas-paas symmetric)?
 *       1
 *     /   \        haan:  ek side ka left subtree doosri ke right ka mirror hai
 *    2     2
 *   / \   / \
 *  3   4 4   3
 * mirror(a, b): dono NULL -> haan; ek NULL -> nahi; values barabar AUR
 *               mirror(a->left, b->right) AND mirror(a->right, b->left).
 * JODIYON ki queue ke saath iterative version bhi. Jaancha: apne hi mirror image se
 * jude tree hamesha symmetric hote hain; random trees lagbhag kabhi nahi (dono versions compare karo).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

static int mirror(const Node *a, const Node *b)
{
    if (!a || !b) return a == b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}
int symmetric(const Node *t) { return !t || mirror(t->left, t->right); }

int symmetric_iter(const Node *t)
{
    if (!t) return 1;
    int n = tree_size(t) + 2, head = 0, tail = 0, ok = 1;
    const Node **q = malloc(2 * n * sizeof *q);
    q[tail++] = t->left; q[tail++] = t->right;
    while (head < tail && ok) {
        const Node *a = q[head++], *b = q[head++];
        if (!a && !b) continue;
        if (!a || !b || a->val != b->val) { ok = 0; break; }
        q[tail++] = a->left;  q[tail++] = b->right;    /* baahari jodi */
        q[tail++] = a->right; q[tail++] = b->left;     /* andar ki jodi */
    }
    free(q);
    return ok;
}

static Node *mirror_copy(const Node *t)
{
    if (!t) return NULL;
    Node *c = new_node(t->val);
    c->left = mirror_copy(t->right);
    c->right = mirror_copy(t->left);
    return c;
}

int main(void)
{
    int a[] = {1, 2, 2, 3, 4, 4, 3}, b[] = {1, 2, 2, NIL, 3, NIL, 3};
    Node *t = tree_from_level(a, 7), *u = tree_from_level(b, 7);
    assert(symmetric(t) && symmetric_iter(t) && !symmetric(u) && !symmetric_iter(u));
    tree_free(t); tree_free(u);
    for (int it = 0; it < 500; it++) {
        Node *half = random_tree(rnd(0, 100), 0, 3);
        Node *root = new_node(7);
        root->left = half;
        root->right = mirror_copy(half);
        assert(symmetric(root) && symmetric_iter(root));
        tree_free(root);
        Node *r = random_tree(rnd(0, 30), 0, 1);
        assert(symmetric(r) == symmetric_iter(r));
        tree_free(r);
    }
    printf("p02 OK\n");
    return 0;
}
