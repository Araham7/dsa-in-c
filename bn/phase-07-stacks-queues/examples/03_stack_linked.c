/*
 * 03_stack_linked.c
 * -----------------
 * বিষয় : Singly linked list-এ stack। HEAD হলো top:
 *   push = head-এ insert, pop = head delete - দুটোই O(1), ক্ষমতার সীমা নেই।
 *
 *   top --> [30] --> [20] --> [10] --> NULL
 *
 * অ্যারে stack বনাম linked stack:
 *   অ্যারে : সংলগ্ন, cache-friendly, resize লাগতে পারে
 *   linked: প্রতি push-এ একটি malloc, প্রতি বস্তুতে বাড়তি পয়েন্টার, কখনো "ভরা" নয়
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct snode { int v; struct snode *next; } SNode;

int push(SNode **top, int v)
{
    SNode *n = malloc(sizeof *n);
    if (!n) return 0;
    n->v = v;
    n->next = *top;
    *top = n;
    return 1;
}

int pop(SNode **top, int *out)
{
    if (!*top) return 0;
    SNode *n = *top;
    *out = n->v;
    *top = n->next;
    free(n);
    return 1;
}

void clear(SNode **top) { int x; while (pop(top, &x)) ; }

int main(void)
{
    SNode *top = NULL;
    for (int i = 1; i <= 3; i++) push(&top, i * 10);
    int x;
    printf("pop order: ");
    while (pop(&top, &x)) printf("%d ", x);
    printf("\n");
    for (int i = 0; i < 1000; i++) push(&top, i);
    clear(&top);                                    /* সব free করো: valgrind পরিষ্কার থাকে */
    assert(top == NULL);
    return 0;
}
