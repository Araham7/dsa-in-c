/*
 * list_util.h - Phase 6-এর উদাহরণ আর সমাধানের ভাগ করা সহায়ক।
 *
 *   Node          singly linked node (int data)
 *   new_node      malloc + ভরো, মেমরি ফুরোলে exit
 *   from_array    অ্যারের একই ক্রমে list বানাও
 *   to_array      list অ্যারেতে কপি করো, দৈর্ঘ্য ফেরত দেয়
 *   equals_array  1 যদি list-এ ঠিক এই মানগুলো থাকে
 *   print_list    "1 -> 2 -> 3 -> NULL"
 *   free_list     প্রতিটি node free করো আর head NULL সেট করো
 *   rnd           পরীক্ষার জন্য ছোট নির্ধারণমূলক random generator
 *
 * সবকিছু "static inline" যাতে প্রতিটি .c ফাইল একে link conflict
 * আর "unused function" সতর্কতা ছাড়া include করতে পারে।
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
    Node dummy = {0, NULL}, *tail = &dummy;     /* dummy node: প্রথমটির জন্য বিশেষ ক্ষেত্র নেই */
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
    return h == NULL;                            /* বাড়তি node নেই */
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
