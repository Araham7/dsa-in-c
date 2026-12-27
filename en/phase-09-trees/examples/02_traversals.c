/* Example 02: The four classic traversals (recursive) + level order (queue).
 *
 *            F
 *          /   \           pre-order  (Node, Left, Right): F B A D C E G I H
 *         B     G          in-order   (Left, Node, Right): A B C D E F G H I
 *        / \     \         post-order (Left, Right, Node): A C E D B H I G F
 *       A   D     I        level order (BFS, by depth)    : F B G A D I C E H
 *          / \   /
 *         C   E H
 *
 * When to use which:
 *   pre-order  : copy / serialise a tree (parent before children)
 *   in-order   : a BST in SORTED order
 *   post-order : delete / free a tree, compute sizes/heights (children before parent)
 *   level order: shortest "depth" questions, printing by levels
 * Real life: reading a book's table of contents is pre-order (chapter title, then sections).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/tree_util.h"

static char buf[64]; static int pos;
static void visit(const Node *t) { buf[pos++] = (char)t->val; }

void preorder(const Node *t)  { if (!t) return; visit(t); preorder(t->left); preorder(t->right); }
void inorder(const Node *t)   { if (!t) return; inorder(t->left); visit(t); inorder(t->right); }
void postorder(const Node *t) { if (!t) return; postorder(t->left); postorder(t->right); visit(t); }

void level_order(const Node *t, int print_levels)
{
    const Node *q[64];
    int head = 0, tail = 0;
    if (t) q[tail++] = t;
    while (head < tail) {
        int width = tail - head;                       /* everything now in the queue = one level */
        if (print_levels) printf("  level:");
        for (int i = 0; i < width; i++) {
            const Node *p = q[head++];
            visit(p);
            if (print_levels) printf(" %c", p->val);
            if (p->left) q[tail++] = p->left;
            if (p->right) q[tail++] = p->right;
        }
        if (print_levels) printf("\n");
    }
}

#define RUN(f, want) do { pos = 0; f; buf[pos] = '\0'; printf("%-12s %s\n", #f, buf); assert(strcmp(buf, want) == 0); } while (0)

int main(void)
{
    int a[] = {'F', 'B', 'G', 'A', 'D', NIL, 'I', NIL, NIL, 'C', 'E', 'H'};
    Node *t = tree_from_level(a, 12);
    RUN(preorder(t), "FBADCEGIH");
    RUN(inorder(t), "ABCDEFGHI");
    RUN(postorder(t), "ACEDBHIGF");
    RUN(level_order(t, 0), "FBGADICEH");
    printf("levels one per line:\n");
    pos = 0; level_order(t, 1);
    tree_free(t);
    return 0;
}
