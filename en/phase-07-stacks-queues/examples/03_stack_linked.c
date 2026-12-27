/*
 * 03_stack_linked.c
 * -----------------
 * Topic : A stack on a singly linked list. The HEAD is the top:
 *   push = insert at head, pop = delete head - both O(1), no capacity limit.
 *
 *   top --> [30] --> [20] --> [10] --> NULL
 *
 * Array stack vs linked stack:
 *   array : contiguous, cache-friendly, may need resizing
 *   linked: one malloc per push, extra pointer per item, never "full"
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
    clear(&top);                                    /* free everything: valgrind stays clean */
    assert(top == NULL);
    return 0;
}
