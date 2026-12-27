/*
 * list_util.h - Phase 6 के उदाहरणों और समाधानों के साझा सहायक।
 *
 *   Node          singly linked node (int data)
 *   new_node      malloc + भरें, मेमोरी ख़त्म हो तो exit
 *   from_array    ऐरे के समान क्रम में list बनाएँ
 *   to_array      list को ऐरे में कॉपी करें, उसकी लंबाई लौटाता है
 *   equals_array  1 अगर list में ठीक यही मान हैं
 *   print_list    "1 -> 2 -> 3 -> NULL"
 *   free_list     हर node free करें और head को NULL सेट करें
 *   rnd           परीक्षणों के लिए छोटा निश्चयात्मक random generator
 *
 * सब कुछ "static inline" है ताकि हर .c फ़ाइल इसे बिना link conflicts
 * और बिना "unused function" warnings के include कर सके।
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
    Node dummy = {0, NULL}, *tail = &dummy;     /* dummy node: पहले के लिए कोई विशेष मामला नहीं */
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
    return h == NULL;                            /* कोई अतिरिक्त nodes नहीं */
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
