/* प्रश्न 01: Binary tree की maximum depth और minimum depth (nodes में)।
 *   min depth = root से नीचे एक LEAF तक सबसे छोटे path पर nodes।
 *   जाल:   1          min depth 2 है (1 -> 2), 1 नहीं: root leaf नहीं है,
 *            \         और ख़ाली left side leaf तक path नहीं है।
 *             2
 * max: recursion।  min: BFS - level order में पहला मिला leaf सबसे उथला है,
 * इसलिए BFS जल्दी रुक सकता है (उथले leaf वाले बड़े, गहरे tree के लिए अच्छा)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

int max_depth(const Node *t) { if (!t) return 0; int a = max_depth(t->left), b = max_depth(t->right); return 1 + (a > b ? a : b); }

int min_depth_rec(const Node *t)
{
    if (!t) return 0;
    if (!t->left) return 1 + min_depth_rec(t->right);   /* सिर्फ़ एक side मौजूद है: वहीं जाना पड़ेगा */
    if (!t->right) return 1 + min_depth_rec(t->left);
    int a = min_depth_rec(t->left), b = min_depth_rec(t->right);
    return 1 + (a < b ? a : b);
}

int min_depth_bfs(const Node *t)
{
    if (!t) return 0;
    int n = tree_size(t), head = 0, tail = 0, depth = 1;
    const Node **q = malloc(n * sizeof *q);
    q[tail++] = t;
    while (head < tail) {
        for (int w = tail - head; w > 0; w--) {
            const Node *p = q[head++];
            if (!p->left && !p->right) { free(q); return depth; }   /* पहला leaf */
            if (p->left) q[tail++] = p->left;
            if (p->right) q[tail++] = p->right;
        }
        depth++;
    }
    free(q);
    return depth;
}

int main(void)
{
    int a[] = {3, 9, 20, NIL, NIL, 15, 7}, b[] = {1, NIL, 2};
    Node *t = tree_from_level(a, 7), *u = tree_from_level(b, 3);
    assert(max_depth(t) == 3 && min_depth_rec(t) == 2 && min_depth_bfs(t) == 2);
    assert(max_depth(u) == 2 && min_depth_rec(u) == 2 && min_depth_bfs(u) == 2);
    tree_free(t); tree_free(u);
    for (int it = 0; it < 500; it++) {
        Node *r = random_tree(rnd(0, 300), 0, 9);
        assert(max_depth(r) == tree_height(r));
        assert(min_depth_rec(r) == min_depth_bfs(r));
        tree_free(r);
    }
    printf("p01 OK\n");
    return 0;
}
