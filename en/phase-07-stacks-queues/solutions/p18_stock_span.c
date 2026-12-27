/* Problem 18: Online stock span. Prices arrive one per day; for each new price
 *             return the span = number of consecutive days (ending today) with
 *             price <= today's.  100 80 60 70 60 75 85 -> 1 1 1 2 1 4 6
 * ONLINE version: a stack of (price, span) pairs. When a new price arrives, pop
 * every pair with price <= today's and ADD its span (those days are covered).
 * Amortised O(1) per day.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int price[5000], span[5000], top; } Spanner;

int next_price(Spanner *s, int p)
{
    int span = 1;
    while (s->top && s->price[s->top - 1] <= p) span += s->span[--s->top];
    s->price[s->top] = p;
    s->span[s->top++] = span;
    return span;
}

int main(void)
{
    Spanner s = {.top = 0};
    int p[] = {100, 80, 60, 70, 60, 75, 85}, e[] = {1, 1, 1, 2, 1, 4, 6};
    for (int i = 0; i < 7; i++) assert(next_price(&s, p[i]) == e[i]);
    int a[3000];
    for (int t = 0; t < 30; t++) {
        Spanner x = {.top = 0};
        int n = rnd(1, 3000);
        for (int i = 0; i < n; i++) {
            a[i] = rnd(1, 50);
            int want = 1;
            while (i - want >= 0 && a[i - want] <= a[i]) want++;
            assert(next_price(&x, a[i]) == want);
        }
    }
    printf("p18 OK\n");
    return 0;
}
