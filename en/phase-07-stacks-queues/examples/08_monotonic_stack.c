/*
 * 08_monotonic_stack.c
 * --------------------
 * Topic : MONOTONIC STACK - for every element, find the nearest bigger/smaller
 *         element to its left or right in O(n) total.
 *
 * NEXT GREATER ELEMENT (to the right):
 *   Keep a stack of indices whose answer is not known yet; their values are
 *   DECREASING from bottom to top. When a[i] arrives, every waiting element
 *   smaller than a[i] has found its answer: pop them and record a[i].
 *
 *   a = [4 5 2 25]
 *   i=0 4 : stack [4]
 *   i=1 5 : 5 > 4 -> NGE(4) = 5, pop;  stack [5]
 *   i=2 2 : stack [5 2]
 *   i=3 25: 25 > 2 -> NGE(2)=25; 25 > 5 -> NGE(5)=25; stack [25]
 *   end   : NGE(25) = -1
 * Each index is pushed once and popped once -> O(n).
 *
 * STOCK SPAN: number of consecutive days up to today with price <= today's.
 *   = distance to the PREVIOUS GREATER element.
 */

#include <stdio.h>
#include <assert.h>

void next_greater(const int *a, int n, int *nge)
{
    int st[1000], top = 0;                        /* indices */
    for (int i = 0; i < n; i++) {
        while (top && a[st[top - 1]] < a[i]) nge[st[--top]] = a[i];
        st[top++] = i;
    }
    while (top) nge[st[--top]] = -1;              /* nothing greater on the right */
}

void stock_span(const int *price, int n, int *span)
{
    int st[1000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && price[st[top - 1]] <= price[i]) top--;    /* pop smaller-or-equal days */
        span[i] = top ? i - st[top - 1] : i + 1;                /* distance to previous greater */
        st[top++] = i;
    }
}

int main(void)
{
    int a[] = {4, 5, 2, 25, 7, 8}, nge[6];
    next_greater(a, 6, nge);
    printf("NGE: ");
    for (int i = 0; i < 6; i++) printf("%d->%d  ", a[i], nge[i]);
    printf("\n");
    int e[] = {5, 25, 25, -1, 8, -1};
    for (int i = 0; i < 6; i++) assert(nge[i] == e[i]);

    int p[] = {100, 80, 60, 70, 60, 75, 85}, sp[7];
    stock_span(p, 7, sp);
    printf("span: ");
    for (int i = 0; i < 7; i++) printf("%d ", sp[i]);
    printf("\n");
    int es[] = {1, 1, 1, 2, 1, 4, 6};
    for (int i = 0; i < 7; i++) assert(sp[i] == es[i]);

    /* brute force check */
    int r[500], g[500];
    unsigned s = 1;
    for (int i = 0; i < 500; i++) { s = s * 1103515245u + 12345u; r[i] = (int)(s >> 16) % 50; }
    next_greater(r, 500, g);
    for (int i = 0; i < 500; i++) {
        int w = -1;
        for (int j = i + 1; j < 500; j++) if (r[j] > r[i]) { w = r[j]; break; }
        assert(g[i] == w);
    }
    return 0;
}
