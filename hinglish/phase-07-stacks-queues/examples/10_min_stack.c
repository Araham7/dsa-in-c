/*
 * 10_min_stack.c
 * --------------
 * Topic : Aisa stack jo O(1) mein apna MINIMUM bhi return karta hai.
 *
 * Ek doosra stack 'mins' rakho: mins[i] = items[0..i] ka minimum.
 *   push x : items.push(x); mins.push(min(x, mins.top))
 *   pop    : dono pop
 *   get_min: mins.top
 * Har operation O(1) rehta hai. Wahi trick max-stack deti hai.
 */

#include <stdio.h>
#include <assert.h>

#define CAP 1000
typedef struct { int items[CAP], mins[CAP], top; } MinStack;

void ms_push(MinStack *s, int x)
{
    int m = (s->top && s->mins[s->top - 1] < x) ? s->mins[s->top - 1] : x;
    s->items[s->top] = x;
    s->mins[s->top] = m;
    s->top++;
}
int ms_pop(MinStack *s)      { return s->items[--s->top]; }
int ms_min(const MinStack *s) { return s->mins[s->top - 1]; }

int main(void)
{
    MinStack s = {.top = 0};
    ms_push(&s, 5); ms_push(&s, 3); ms_push(&s, 7); ms_push(&s, 2);
    assert(ms_min(&s) == 2);
    ms_pop(&s);  assert(ms_min(&s) == 3);     /* 2 hataya: minimum wapas 3 par */
    ms_pop(&s);  assert(ms_min(&s) == 3);
    ms_pop(&s);  assert(ms_min(&s) == 5);
    printf("min after each pop: 3 3 5 (correct)\n");

    ms_pop(&s);                                   /* random test se pehle khaali karo */
    assert(s.top == 0);
    unsigned r = 99;
    int shadow[CAP], n = 0;
    for (int t = 0; t < 20000; t++) {             /* scan ke khilaaf random test */
        r = r * 1664525u + 1013904223u;
        if ((r >> 28) < 9 && n < CAP) { int x = (int)(r >> 8) % 1000; ms_push(&s, x); shadow[n++] = x; }
        else if (n) { assert(ms_pop(&s) == shadow[--n]); }
        if (n) { int m = shadow[0]; for (int i = 1; i < n; i++) if (shadow[i] < m) m = shadow[i]; assert(ms_min(&s) == m); }
    }
    return 0;
}
