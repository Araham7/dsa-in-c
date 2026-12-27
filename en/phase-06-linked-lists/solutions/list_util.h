/*
 * list_util.h - helpers shared by the examples and solutions of Phase 6.
 *
 *   Node          singly linked node (int data)
 *   new_node      malloc + fill, exits on out-of-memory
 *   from_array    build a list in the same order as an array
 *   to_array      copy a list into an array, returns its length
 *   equals_array  1 if the list holds exactly these values
 *   print_list    "1 -> 2 -> 3 -> NULL"
 *   free_list     free every node and set the head to NULL
 *   rnd           tiny deterministic random generator for tests
 *
 * Everything is "static inline" so each .c file can include it without link
 * conflicts and without "unused function" warnings.
 */
#ifndef LIST_UTIL_H
#define LIST_UTIL_H
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} Node;

static inline Node *new_node(int v)
{
    Node *n = malloc(sizeof *n);
    if (!n) { fprintf(stderr, "out of memory\n"); exit(1); }
    n->data = v;
    n->next = NULL;
    return n;
}

static inline Node *from_array(const int *a, int n)
{
    Node dummy = {0, NULL}, *tail = &dummy;     /* dummy node: no special case for the first */
    for (int i = 0; i < n; i++) { tail->next = new_node(a[i]); tail = tail->next; }
    return dummy.next;
}

static inline int to_array(const Node *h, int *out)
{
    int k = 0;
    for (; h; h = h->next) out[k++] = h->data;
    return k;
}

static inline int equals_array(const Node *h, const int *a, int n)
{
    for (int i = 0; i < n; i++, h = h->next)
        if (!h || h->data != a[i]) return 0;
    return h == NULL;                            /* no extra nodes */
}

static inline void print_list(const Node *h)
{
    for (; h; h = h->next) printf("%d -> ", h->data);
    printf("NULL\n");
}

static inline void free_list(Node **head)
{
    Node *cur = *head;
    while (cur) { Node *nx = cur->next; free(cur); cur = nx; }
    *head = NULL;
}

static unsigned long long rnd_state = 0x2545F4914F6CDD1DULL;
static inline int rnd(int lo, int hi)
{
    rnd_state ^= rnd_state << 13; rnd_state ^= rnd_state >> 7; rnd_state ^= rnd_state << 17;
    return lo + (int)((rnd_state >> 33) % (unsigned long long)(hi - lo + 1));
}
#endif
