/* Problem 09: All ROOT-TO-LEAF paths whose values add up to a target.
 *   target 22:        5
 *                    / \          paths: 5 4 11 2   and   5 8 4 5
 *                   4   8
 *                  /   / \
 *                 11  13  4
 *                /  \    / \
 *               7    2  5   1
 * Backtracking (Phase 4): keep the current path in an array; push on the way
 * down, pop on the way back. Record when we are at a LEAF and the sum matches.
 * Checked against an independent enumeration of all leaves via parent links.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "tree_util.h"

#define MAXP 512
static int path[MAXP], plen;
static int found[256][MAXP], flen[256], nfound;

static void dfs(const Node *t, long long remaining)
{
    if (!t) return;
    path[plen++] = t->val;                             /* choose */
    remaining -= t->val;
    if (!t->left && !t->right && remaining == 0) {     /* leaf with the right sum */
        memcpy(found[nfound], path, plen * sizeof(int));
        flen[nfound++] = plen;
    }
    dfs(t->left, remaining);
    dfs(t->right, remaining);
    plen--;                                            /* un-choose */
}
int path_sums(const Node *t, long long target) { plen = nfound = 0; dfs(t, target); return nfound; }

/* reference: every leaf, path rebuilt from parent links, in pre-order leaf order */
static const Node *nd[600]; static int par[600], cnt;
static void collect(const Node *t, int p) { if (!t) return; int me = cnt++; nd[me] = t; par[me] = p; collect(t->left, me); collect(t->right, me); }

int main(void)
{
    int a[] = {5, 4, 8, 11, NIL, 13, 4, 7, 2, NIL, NIL, 5, 1};
    Node *t = tree_from_level(a, 13);
    assert(path_sums(t, 22) == 2 && flen[0] == 4 && found[0][2] == 11 && found[1][1] == 8);
    tree_free(t);
    for (int it = 0; it < 500; it++) {
        Node *r = random_tree(rnd(1, 200), -3, 3);
        int target = rnd(-6, 6);
        int k = path_sums(r, target), j = 0;
        cnt = 0;
        collect(r, -1);
        for (int i = 0; i < cnt; i++) {
            if (nd[i]->left || nd[i]->right) continue;
            int tmp[MAXP], L = 0;
            long long s = 0;
            for (int x = i; x >= 0; x = par[x]) { tmp[L++] = nd[x]->val; s += nd[x]->val; }
            if (s != target) continue;
            assert(j < k && flen[j] == L);
            for (int q = 0; q < L; q++) assert(found[j][q] == tmp[L - 1 - q]);
            j++;
        }
        assert(j == k);
        tree_free(r);
    }
    printf("p09 OK\n");
    return 0;
}
