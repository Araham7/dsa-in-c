/* Problem 23: A stack with push, pop, top, get_min AND get_max, all O(1).
 *   Space-saving min trick: push onto 'mins' only when x <= current min
 *   (pop it again only when the popped value equals mins.top).
 * Checked against a reference that scans the whole stack.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define CAP 5000
typedef struct { int a[CAP], n, mins[CAP], nmin, maxs[CAP], nmax; } MMStack;

void push(MMStack *s, int x)
{
    s->a[s->n++] = x;
    if (!s->nmin || x <= s->mins[s->nmin - 1]) s->mins[s->nmin++] = x;    /* only new minimums */
    if (!s->nmax || x >= s->maxs[s->nmax - 1]) s->maxs[s->nmax++] = x;
}
int pop(MMStack *s)
{
    int x = s->a[--s->n];
    if (x == s->mins[s->nmin - 1]) s->nmin--;
    if (x == s->maxs[s->nmax - 1]) s->nmax--;
    return x;
}
int get_min(const MMStack *s) { return s->mins[s->nmin - 1]; }
int get_max(const MMStack *s) { return s->maxs[s->nmax - 1]; }

int main(void)
{
    static MMStack s;
    for (int t = 0; t < 100000; t++) {
        if ((rnd(0, 2) && s.n < CAP) || s.n == 0) push(&s, rnd(-50, 50));
        else pop(&s);
        if (s.n) {
            int mn = s.a[0], mx = s.a[0];
            for (int i = 1; i < s.n; i++) { if (s.a[i] < mn) mn = s.a[i]; if (s.a[i] > mx) mx = s.a[i]; }
            assert(get_min(&s) == mn && get_max(&s) == mx);
        }
    }
    printf("p23 OK\n");
    return 0;
}
