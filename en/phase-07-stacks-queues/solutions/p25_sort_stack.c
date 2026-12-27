/* Problem 25: Sort a stack so the SMALLEST is on top, using
 *   (a) one extra stack: pop x from the input; move bigger items from 'sorted'
 *       back to the input until x fits; push x.  (O(n^2), O(n) extra)
 *   (b) recursion only (the call stack is the extra storage):
 *       sort(s): pop x, sort(rest), insert x into the sorted rest
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int a[512]; int n; } St;
static void push(St *s, int x) { s->a[s->n++] = x; }
static int pop(St *s) { return s->a[--s->n]; }
static int top(const St *s) { return s->a[s->n - 1]; }

void sort_with_stack(St *in)
{
    St sorted = {.n = 0};                    /* will hold the LARGEST at the top */
    while (in->n) {
        int x = pop(in);
        while (sorted.n && top(&sorted) > x) push(in, pop(&sorted));
        push(&sorted, x);
    }
    while (sorted.n) push(in, pop(&sorted)); /* reverse: smallest ends on top */
}

static void insert_sorted(St *s, int x)      /* s has the smallest on top */
{
    if (!s->n || x <= top(s)) { push(s, x); return; }
    int t = pop(s);
    insert_sorted(s, x);
    push(s, t);
}
void sort_recursive(St *s)
{
    if (!s->n) return;
    int x = pop(s);
    sort_recursive(s);
    insert_sorted(s, x);
}

int main(void)
{
    for (int t = 0; t < 300; t++) {
        St a = {.n = 0}, b = {.n = 0};
        int n = rnd(0, 200);
        for (int i = 0; i < n; i++) { int v = rnd(-20, 20); push(&a, v); push(&b, v); }
        sort_with_stack(&a);
        sort_recursive(&b);
        for (int i = 1; i < n; i++) { assert(a.a[i - 1] >= a.a[i]); assert(b.a[i - 1] >= b.a[i]); }   /* top = smallest */
        for (int i = 0; i < n; i++) assert(a.a[i] == b.a[i]);
    }
    printf("p25 OK\n");
    return 0;
}
