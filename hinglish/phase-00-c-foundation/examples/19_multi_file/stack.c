/*
 * stack.c  -  stack.h mein declare kiye functions ka IMPLEMENTATION
 */
#include <stdlib.h>
#include "stack.h"     /* quotes = pehle apna folder dhoondho */

/* function par 'static' = SIRF is file ke andar dikhta hai (private helper) */
static int is_full(const Stack *s)
{
    return s->top == s->capacity;
}

int stack_init(Stack *s, size_t capacity)
{
    s->items = malloc(capacity * sizeof *s->items);
    s->top = 0;
    s->capacity = s->items ? capacity : 0;
    return s->items != NULL;
}

int stack_push(Stack *s, int value)
{
    if (is_full(s)) return 0;
    s->items[s->top++] = value;
    return 1;
}

int stack_pop(Stack *s, int *out)
{
    if (stack_is_empty(s)) return 0;
    *out = s->items[--s->top];
    return 1;
}

int stack_is_empty(const Stack *s)
{
    return s->top == 0;
}

void stack_free(Stack *s)
{
    free(s->items);
    s->items = NULL;
    s->top = s->capacity = 0;
}
