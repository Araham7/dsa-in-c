/*
 * 03_stack_linked.c
 * -----------------
 * विषय : Singly linked list पर stack। HEAD top है:
 *   push = head पर insert, pop = head delete - दोनों O(1), कोई क्षमता सीमा नहीं।
 *
 *   top --> [30] --> [20] --> [10] --> NULL
 *
 * ऐरे stack बनाम linked stack:
 *   ऐरे : सटा हुआ, cache-friendly, resize की ज़रूरत पड़ सकती है
 *   linked: हर push पर एक malloc, हर वस्तु पर अतिरिक्त पॉइंटर, कभी "भरा" नहीं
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
    clear(&top);                                    /* सब free करें: valgrind साफ़ रहता है */
    assert(top == NULL);
    return 0;
}
