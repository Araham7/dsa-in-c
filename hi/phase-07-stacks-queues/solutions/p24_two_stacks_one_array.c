/* प्रश्न 24: आकार N के एक ऐरे को साझा करते दो stacks, बिना जगह बर्बाद किए:
 *   stack 1 बाएँ से बढ़ता है (index 0 से ऊपर),
 *   stack 2 दाएँ से बढ़ता है (index N-1 से नीचे)।
 *   Overflow सिर्फ़ तब जब दोनों tops मिलें - हर slot किसी भी stack के काम आ सकता है।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define N 10
typedef struct { int a[N]; int top1, top2; } TwoStacks;      /* top1 = बाईं ओर अगला ख़ाली, top2 = दाईं ओर अगला ख़ाली */

void ts_init(TwoStacks *s) { s->top1 = 0; s->top2 = N - 1; }
int push1(TwoStacks *s, int x) { if (s->top1 > s->top2) return 0; s->a[s->top1++] = x; return 1; }
int push2(TwoStacks *s, int x) { if (s->top1 > s->top2) return 0; s->a[s->top2--] = x; return 1; }
int pop1(TwoStacks *s, int *x) { if (s->top1 == 0) return 0; *x = s->a[--s->top1]; return 1; }
int pop2(TwoStacks *s, int *x) { if (s->top2 == N - 1) return 0; *x = s->a[++s->top2]; return 1; }

int main(void)
{
    TwoStacks s;
    ts_init(&s);
    for (int i = 0; i < 7; i++) assert(push1(&s, i));
    for (int i = 0; i < 3; i++) assert(push2(&s, 100 + i));
    assert(!push1(&s, 99) && !push2(&s, 99));                 /* सभी 10 slots इस्तेमाल हुए */
    int x;
    assert(pop2(&s, &x) && x == 102 && pop1(&s, &x) && x == 6);
    int r1[N], n1 = 0, r2[N], n2 = 0;                         /* दो reference stacks के विरुद्ध random परीक्षण */
    ts_init(&s);
    for (int t = 0; t < 20000; t++) {
        int op = rnd(0, 3), v = rnd(0, 99);
        if (op == 0) { int ok = push1(&s, v); assert(ok == (n1 + n2 < N)); if (ok) r1[n1++] = v; }
        if (op == 1) { int ok = push2(&s, v); assert(ok == (n1 + n2 < N)); if (ok) r2[n2++] = v; }
        if (op == 2) { int ok = pop1(&s, &x); assert(ok == (n1 > 0)); if (ok) assert(x == r1[--n1]); }
        if (op == 3) { int ok = pop2(&s, &x); assert(ok == (n2 > 0)); if (ok) assert(x == r2[--n2]); }
    }
    printf("p24 OK\n");
    return 0;
}
