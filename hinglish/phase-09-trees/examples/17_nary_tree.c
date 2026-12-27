/* Example 17: N-ARY trees (kitne bhi children) - jaise ek FILE SYSTEM.
 *
 * Do aam representations:
 *   (a) child pointers ka array (badhne wala)
 *   (b) LEFT-CHILD RIGHT-SIBLING: har node ke bas do pointers,
 *       'child' (pehla child) aur 'sibling' (agla bhai). Koi bhi tree bhes badla
 *       binary tree ban jaata hai - C mein aur fixed-size embedded pools mein kaam ka.
 *          /                     /
 *        / | \                   |child
 *     bin etc home     ->       bin -sib-> etc -sib-> home
 *                                                      |child
 *                                                     user
 * (b) ke saath dikhaya gaya: paths se directory tree banao, use `tree` ki tarah print karo,
 * folder ka kul size (post-order), aur depth (pre-order).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct FNode { char name[24]; long size; struct FNode *child, *sibling; } FNode;

static FNode *mk(const char *name, long size) { FNode *n = calloc(1, sizeof *n); strcpy(n->name, name); n->size = size; return n; }

static FNode *get_child(FNode *dir, const char *name)  /* dhoondho ya banao, children alphabetical kram mein rakhe */
{
    FNode **link = &dir->child;
    while (*link && strcmp((*link)->name, name) < 0) link = &(*link)->sibling;
    if (*link && strcmp((*link)->name, name) == 0) return *link;
    FNode *n = mk(name, 0);
    n->sibling = *link;
    *link = n;
    return n;
}

void add_file(FNode *root, const char *path, long size)   /* "home/user/a.txt" jaisa path */
{
    char buf[128];
    strcpy(buf, path);
    FNode *cur = root;
    for (char *part = strtok(buf, "/"); part; part = strtok(NULL, "/")) cur = get_child(cur, part);
    cur->size = size;
}

long total_size(const FNode *n)                        /* post-order: pehle children */
{
    long s = n->size;
    for (const FNode *c = n->child; c; c = c->sibling) s += total_size(c);
    return s;
}

void print_tree(const FNode *n, int depth)             /* pre-order: pehle parent */
{
    printf("%*s%s%s (%ld)\n", 2 * depth, "", n->name, n->child ? "/" : "", total_size(n));
    for (const FNode *c = n->child; c; c = c->sibling) print_tree(c, depth + 1);
}

int count_nodes(const FNode *n) { int k = 1; for (const FNode *c = n->child; c; c = c->sibling) k += count_nodes(c); return k; }
int max_depth(const FNode *n) { int d = 0; for (const FNode *c = n->child; c; c = c->sibling) { int x = max_depth(c); if (x > d) d = x; } return d + 1; }
void ffree(FNode *n) { while (n) { FNode *s = n->sibling; ffree(n->child); free(n); n = s; } }

int main(void)
{
    FNode *root = mk("", 0);
    add_file(root, "home/user/notes.txt", 120);
    add_file(root, "home/user/photo.jpg", 3000);
    add_file(root, "home/guest/readme.md", 40);
    add_file(root, "etc/hosts", 200);
    add_file(root, "bin/ls", 1500);
    print_tree(root, 0);
    assert(total_size(root) == 4860 && count_nodes(root) == 11 && max_depth(root) == 4);
    assert(total_size(get_child(get_child(root, "home"), "user")) == 3120);
    ffree(root);
    printf("n-ary tree OK\n");
    return 0;
}
