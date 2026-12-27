/*
 * 08_monotonic_stack.c
 * --------------------
 * विषय : MONOTONIC STACK - हर तत्व के लिए, उसके बाएँ या दाएँ सबसे पास का बड़ा/छोटा
 *         तत्व कुल O(n) में खोजें।
 *
 * NEXT GREATER ELEMENT (दाईं ओर):
 *   उन indices का stack रखें जिनका उत्तर अभी पता नहीं; उनके मान
 *   नीचे से ऊपर घटते हैं। जब a[i] आता है, हर इंतज़ार करता तत्व
 *   जो a[i] से छोटा है अपना उत्तर पा लेता है: उन्हें pop करें और a[i] दर्ज करें।
 *
 *   a = [4 5 2 25]
 *   i=0 4 : stack [4]
 *   i=1 5 : 5 > 4 -> NGE(4) = 5, pop;  stack [5]
 *   i=2 2 : stack [5 2]
 *   i=3 25: 25 > 2 -> NGE(2)=25; 25 > 5 -> NGE(5)=25; stack [25]
 *   end   : NGE(25) = -1
 * हर index एक बार push और एक बार pop होता है -> O(n)।
 *
 * STOCK SPAN: आज तक लगातार दिनों की संख्या जिनकी कीमत <= आज की।
 *   = पिछले बड़े तत्व तक की दूरी।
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
    while (top) nge[st[--top]] = -1;              /* दाईं ओर कुछ बड़ा नहीं */
}

void stock_span(const int *price, int n, int *span)
{
    int st[1000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && price[st[top - 1]] <= price[i]) top--;    /* छोटे-या-बराबर दिन pop करें */
        span[i] = top ? i - st[top - 1] : i + 1;                /* पिछले बड़े तक की दूरी */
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

    /* brute force जाँच */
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
