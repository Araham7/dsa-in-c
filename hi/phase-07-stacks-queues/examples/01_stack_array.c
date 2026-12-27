/*
 * 01_stack_array.c
 * ----------------
 * विषय : निश्चित-आकार ऐरे में सहेजा STACK।
 *
 * Stack = Last In, First Out (LIFO)। सिर्फ़ TOP तक पहुँच है।
 *   push(x) : x को ऊपर रखें         O(1)
 *   pop()   : top हटाएँ             O(1)
 *   peek()  : top पढ़ें              O(1)
 *
 *   index:  0    1    2    3
 *         [ 10 | 20 | 30 |    ]       top = 3 (वस्तुओं की संख्या = अगली ख़ाली जगह)
 *                      ^ peek
 *
 * दो error मामले जो हर stack को सँभालने चाहिए:
 *   OVERFLOW  : भरे stack पर push
 *   UNDERFLOW : ख़ाली stack पर pop/peek
 * फ़ंक्शन 1 (ok) / 0 (error) लौटाते हैं और मान out-parameters से देते हैं।
 */

#include <stdio.h>
#include <assert.h>

#define CAP 4

typedef struct {
    int items[CAP];
    int top;               /* वस्तुओं की संख्या; items[top-1] top है */
} Stack;

void init(Stack *s)            { s->top = 0; }
int  is_empty(const Stack *s)  { return s->top == 0; }
int  is_full(const Stack *s)   { return s->top == CAP; }
int  size(const Stack *s)      { return s->top; }

int push(Stack *s, int x)
{
    if (is_full(s)) return 0;          /* overflow */
    s->items[s->top++] = x;            /* सहेजें, फिर top ऊपर ले जाएँ */
    return 1;
}

int pop(Stack *s, int *out)
{
    if (is_empty(s)) return 0;         /* underflow */
    *out = s->items[--s->top];         /* top नीचे ले जाएँ, फिर पढ़ें */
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
    while (pop(&s, &x)) printf("%d ", x);              /* 40 30 20 10: अंत में आया, पहले गया */
    printf("\n");
    assert(!pop(&s, &x) && !peek(&s, &x));             /* underflow पकड़ा गया */
    printf("pop on empty -> UNDERFLOW detected\n");
    return 0;
}
