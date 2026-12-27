/*
 * 01_stack_array.c
 * ----------------
 * Topic : A STACK stored in a fixed-size array.
 *
 * Stack = Last In, First Out (LIFO). Only the TOP is accessible.
 *   push(x) : put x on top            O(1)
 *   pop()   : remove the top          O(1)
 *   peek()  : read the top            O(1)
 *
 *   index:  0    1    2    3
 *         [ 10 | 20 | 30 |    ]       top = 3 (number of items = next free slot)
 *                      ^ peek
 *
 * Two error cases every stack must handle:
 *   OVERFLOW  : push on a full stack
 *   UNDERFLOW : pop/peek on an empty stack
 * Functions return 1 (ok) / 0 (error) and give values through out-parameters.
 */

#include <stdio.h>
#include <assert.h>

#define CAP 4

typedef struct {
    int items[CAP];
    int top;               /* number of items; items[top-1] is the top */
} Stack;

void init(Stack *s)            { s->top = 0; }
int  is_empty(const Stack *s)  { return s->top == 0; }
int  is_full(const Stack *s)   { return s->top == CAP; }
int  size(const Stack *s)      { return s->top; }

int push(Stack *s, int x)
{
    if (is_full(s)) return 0;          /* overflow */
    s->items[s->top++] = x;            /* store, then move top up */
    return 1;
}

int pop(Stack *s, int *out)
{
    if (is_empty(s)) return 0;         /* underflow */
    *out = s->items[--s->top];         /* move top down, then read */
    return 1;
}

int peek(const Stack *s, int *out)
{
    if (is_empty(s)) return 0;
    *out = s->items[s->top - 1];
    return 1;
}

int main(void)
{
    Stack s;
    init(&s);
    for (int i = 1; i <= 5; i++)
        printf("push %d -> %s\n", i * 10, push(&s, i * 10) ? "ok" : "OVERFLOW");
    int x;
    assert(peek(&s, &x) && x == 40 && size(&s) == 4);
    printf("pop order: ");
    while (pop(&s, &x)) printf("%d ", x);              /* 40 30 20 10: last in, first out */
    printf("\n");
    assert(!pop(&s, &x) && !peek(&s, &x));             /* underflow detected */
    printf("pop on empty -> UNDERFLOW detected\n");
    return 0;
}
