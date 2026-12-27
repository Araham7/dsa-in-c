/*
 * 10_min_stack.c
 * --------------
 * Topic : A stack that also returns its MINIMUM in O(1).
 *
 * Keep a second stack 'mins': mins[i] = minimum of items[0..i].
 *   push x : items.push(x); mins.push(min(x, mins.top))
 *   pop    : pop both
 *   get_min: mins.top
 * Every operation stays O(1). The same trick gives a max-stack.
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
    ms_pop(&s);  assert(ms_min(&s) == 3);     /* 2 removed: minimum goes back to 3 */
    ms_pop(&s);  assert(ms_min(&s) == 3);
    ms_pop(&s);  assert(ms_min(&s) == 5);
    printf("min after each pop: 3 3 5 (correct)\n");

    ms_pop(&s);                                   /* empty it before the random test */
    assert(s.top == 0);
    unsigned r = 99;
    int shadow[CAP], n = 0;
    for (int t = 0; t < 20000; t++) {             /* random test against a scan */
        r = r * 1664525u + 1013904223u;
        if ((r >> 28) < 9 && n < CAP) { int x = (int)(r >> 8) % 1000; ms_push(&s, x); shadow[n++] = x; }
        else if (n) { assert(ms_pop(&s) == shadow[--n]); }
        if (n) { int m = shadow[0]; for (int i = 1; i < n; i++) if (shadow[i] < m) m = shadow[i]; assert(ms_min(&s) == m); }
    }
    return 0;
}
