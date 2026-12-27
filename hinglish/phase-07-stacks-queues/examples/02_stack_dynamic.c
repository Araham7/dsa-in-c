/*
 * 02_stack_dynamic.c
 * ------------------
 * Topic : BADHNE wala stack - Phase 0 ka dynamic array, aakhir mein push/pop
 *         ke saath. Bharne par capacity double hoti hai -> push amortised O(1) hai,
 *         aur koi overflow nahi (jab tak memory khatam na ho).
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
    int *data;
    int top, cap;
} Stack;

int st_init(Stack *s)  { s->top = 0; s->cap = 4; s->data = malloc(s->cap * sizeof *s->data); return s->data != NULL; }
void st_free(Stack *s) { free(s->data); s->data = NULL; s->top = s->cap = 0; }

int st_push(Stack *s, int x)
{
    if (s->top == s->cap) {
        int *t = realloc(s->data, 2 * s->cap * sizeof *t);
        if (!t) return 0;
        s->data = t;
        s->cap *= 2;
    }
    s->data[s->top++] = x;
    return 1;
}

int st_pop(Stack *s, int *out)
{
    if (s->top == 0) return 0;
    *out = s->data[--s->top];
    return 1;
}

int main(void)
{
    Stack s;
    if (!st_init(&s)) return 1;
    for (int i = 0; i < 100000; i++) assert(st_push(&s, i));
    printf("100000 pushes, capacity grew to %d\n", s.cap);
    int x;
    for (int i = 99999; i >= 0; i--) { assert(st_pop(&s, &x) && x == i); }
    assert(!st_pop(&s, &x));
    st_free(&s);
    return 0;
}
