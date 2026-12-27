/*
 * 01_stack_array.c
 * ----------------
 * বিষয় : স্থির-আকার অ্যারেতে রাখা STACK।
 *
 * Stack = Last In, First Out (LIFO)। শুধু TOP-এ পৌঁছানো যায়।
 *   push(x) : x ওপরে রাখো           O(1)
 *   pop()   : top সরাও              O(1)
 *   peek()  : top পড়ো              O(1)
 *
 *   index:  0    1    2    3
 *         [ 10 | 20 | 30 |    ]       top = 3 (বস্তুর সংখ্যা = পরের ফাঁকা ঘর)
 *                      ^ peek
 *
 * দুটি error ক্ষেত্র যা প্রতিটি stack-এর সামলানো উচিত:
 *   OVERFLOW  : ভরা stack-এ push
 *   UNDERFLOW : ফাঁকা stack-এ pop/peek
 * ফাংশন 1 (ok) / 0 (error) ফেরত দেয় আর মান out-parameter দিয়ে দেয়।
 */

#include <stdio.h>
#include <assert.h>

#define CAP 4

typedef struct {
    int items[CAP];
    int top;               /* বস্তুর সংখ্যা; items[top-1] হলো top */
} Stack;

void init(Stack *s)            { s->top = 0; }
int  is_empty(const Stack *s)  { return s->top == 0; }
int  is_full(const Stack *s)   { return s->top == CAP; }
int  size(const Stack *s)      { return s->top; }

int push(Stack *s, int x)
{
    if (is_full(s)) return 0;          /* overflow */
    s->items[s->top++] = x;            /* রাখো, তারপর top ওপরে নাও */
    return 1;
}

int pop(Stack *s, int *out)
{
    if (is_empty(s)) return 0;         /* underflow */
    *out = s->items[--s->top];         /* top নিচে নাও, তারপর পড়ো */
    return 1;
}

int peek(const Stack *s, int *out)
{
    if (is_empty(s)) return 0;
    *out = s->items[s->top - 1];
    return 1;
}

int main(void)
{
    Stack s;
    init(&s);
    for (int i = 1; i <= 5; i++)
        printf("push %d -> %s\n", i * 10, push(&s, i * 10) ? "ok" : "OVERFLOW");
    int x;
    assert(peek(&s, &x) && x == 40 && size(&s) == 4);
    printf("pop order: ");
    while (pop(&s, &x)) printf("%d ", x);              /* 40 30 20 10: শেষে এলে আগে যায় */
    printf("\n");
    assert(!pop(&s, &x) && !peek(&s, &x));             /* underflow ধরা পড়েছে */
    printf("pop on empty -> UNDERFLOW detected\n");
    return 0;
}
