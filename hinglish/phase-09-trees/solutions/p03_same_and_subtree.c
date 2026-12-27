/* Problem 03: (a) Kya do trees same hain?  (b) Kya t, s ka SUBTREE hai (s ka koi node
 *             jiska poora subtree t ke barabar ho)?
 * (b) saral: s ke har node ke liye, same(node, t) test karo       O(|s| * |t|)
 *     tez: dono ko null markers ke saath serialise karo aur s ki string ke andar t ki
 *     string dhoondho. Tokens delimited hone chahiye (",12,#,#" vs ",2,#,#" - aage ke
 *     comma ke bina "2", "12" ke andar match ho jaata!).  Ek doosre ke khilaaf jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "tree_util.h"

int same(const Node *a, const Node *b) { if (!a || !b) return a == b; return a->val == b->val && same(a->left, b->left) && same(a->right, b->right); }

int is_subtree(const Node *s, const Node *t)
{
    if (!t) return 1;
    if (!s) return 0;
    return same(s, t) || is_subtree(s->left, t) || is_subtree(s->right, t);
}

static void ser(const Node *t, char *out)
{
    if (!t) { strcat(out, ",#"); return; }
    sprintf(out + strlen(out), ",%d", t->val);          /* aage ka comma = token ki seema */
    ser(t->left, out);
    ser(t->right, out);
}
int is_subtree_string(const Node *s, const Node *t)
{
    char *a = calloc(20 * (tree_size(s) * 2 + 2), 1), *b = calloc(20 * (tree_size(t) * 2 + 2), 1);
    ser(s, a); ser(t, b);
    int r = strstr(a, b) != NULL;
    free(a); free(b);
    return r;
}

int main(void)
{
    int s1[] = {3, 4, 5, 1, 2}, t1[] = {4, 1, 2}, s2[] = {3, 4, 5, 1, 2, NIL, NIL, NIL, NIL, 0};
    Node *s = tree_from_level(s1, 5), *t = tree_from_level(t1, 3), *s3 = tree_from_level(s2, 10);
    assert(is_subtree(s, t) && !is_subtree(s3, t) && is_subtree_string(s, t) && !is_subtree_string(s3, t));
    tree_free(s); tree_free(t); tree_free(s3);
    int x[] = {12}, y[] = {2};
    Node *a = tree_from_level(x, 1), *b = tree_from_level(y, 1);
    assert(!is_subtree_string(a, b));                  /* delimiter maayne rakhta hai */
    tree_free(a); tree_free(b);
    for (int it = 0; it < 2000; it++) {
        Node *big = random_tree(rnd(0, 60), 0, 2), *small = random_tree(rnd(0, 4), 0, 2);
        assert(is_subtree(big, small) == is_subtree_string(big, small));
        assert(same(big, big));
        tree_free(big); tree_free(small);
    }
    printf("p03 OK\n");
    return 0;
}
