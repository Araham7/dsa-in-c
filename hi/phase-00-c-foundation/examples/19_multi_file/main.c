/*
 * main.c  -  stack मॉड्यूल का उपयोग करता है। इसे सिर्फ़ वही पता है जो stack.h बताता है।
 *
 * हाथ से बिल्ड:  gcc -Wall -Wextra -g main.c stack.c -o stack_demo
 * या बस:          make
 */
#include <stdio.h>
#include "stack.h"

int main(void)
{
    Stack s;
    if (!stack_init(&s, 3)) return 1;

    for (int i = 1; i <= 4; i++) {
        if (stack_push(&s, i * 100))
            printf("pushed %d\n", i * 100);
        else
            printf("stack full, could not push %d\n", i * 100);
    }

    int v;
    while (stack_pop(&s, &v))
        printf("popped %d\n", v);

    stack_free(&s);
    return 0;
}
