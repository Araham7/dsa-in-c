/*
 * 01_stack_array.c
 * ----------------
 * Topic : Fixed-size array mein store STACK.
 *
 * Stack = Last In, First Out (LIFO). Sirf TOP tak pahunch hai.
 *   push(x) : x ko upar rakho       O(1)
 *   pop()   : top hatao             O(1)
 *   peek()  : top padho             O(1)
 *
 *   index:  0    1    2    3
 *         [ 10 | 20 | 30 |    ]       top = 3 (items ki sankhya = agli khaali jagah)
 *                      ^ peek
 *
 * Do error cases jo har stack ko sambhalne chahiye:
 *   OVERFLOW  : bhare stack par push
 *   UNDERFLOW : khaali stack par pop/peek
 * Functions 1 (ok) / 0 (error) return karte hain aur values out-parameters se dete hain.
 */

#include <stdio.h>
#include <assert.h>

#define CAP 4

typedef struct {
    int items[CAP];
    int top;               /* items ki sankhya; items[top-1] top hai */
} Stack;

void init(Stack *s)            { s->top = 0; }
int  is_empty(const Stack *s)  { return s->top == 0; }
int  is_full(const Stack *s)   { return s->top == CAP; }
int  size(const Stack *s)      { return s->top; }

int push(Stack *s, int x)
{
    if (is_full(s)) return 0;          /* overflow */
    s->items[s->top++] = x;            /* store karo, phir top upar le jao */
    return 1;
}

int pop(Stack *s, int *out)
{
    if (is_empty(s)) return 0;         /* underflow */
    *out = s->items[--s->top];         /* top neeche le jao, phir padho */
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
    while (pop(&s, &x)) printf("%d ", x);              /* 40 30 20 10: aakhir mein aaya, pehle gaya */
    printf("\n");
    assert(!pop(&s, &x) && !peek(&s, &x));             /* underflow pakda gaya */
    printf("pop on empty -> UNDERFLOW detected\n");
    return 0;
}
