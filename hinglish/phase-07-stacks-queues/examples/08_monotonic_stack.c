/*
 * 08_monotonic_stack.c
 * --------------------
 * Topic : MONOTONIC STACK - har element ke liye, uske left ya right mein sabse paas ka bada/chhota
 *         element kul O(n) mein dhoondho.
 *
 * NEXT GREATER ELEMENT (right mein):
 *   Un indices ka stack rakho jinka jawab abhi pata nahi; unki values
 *   neeche se upar GHATTI hain. Jab a[i] aata hai, har intezaar karta element
 *   jo a[i] se chhota hai apna jawab pa leta hai: unhe pop karo aur a[i] darj karo.
 *
 *   a = [4 5 2 25]
 *   i=0 4 : stack [4]
 *   i=1 5 : 5 > 4 -> NGE(4) = 5, pop;  stack [5]
 *   i=2 2 : stack [5 2]
 *   i=3 25: 25 > 2 -> NGE(2)=25; 25 > 5 -> NGE(5)=25; stack [25]
 *   end   : NGE(25) = -1
 * Har index ek baar push aur ek baar pop hota hai -> O(n).
 *
 * STOCK SPAN: aaj tak lagaatar dinon ki sankhya jinki price <= aaj ki.
 *   = PICHHLE BADE element tak ki doori.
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
    while (top) nge[st[--top]] = -1;              /* right mein kuch bada nahi */
}

void stock_span(const int *price, int n, int *span)
{
    int st[1000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && price[st[top - 1]] <= price[i]) top--;    /* chhote-ya-barabar din pop karo */
        span[i] = top ? i - st[top - 1] : i + 1;                /* pichhle bade tak ki doori */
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
