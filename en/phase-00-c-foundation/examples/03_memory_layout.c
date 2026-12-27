/*
 * 03_memory_layout.c
 * ------------------
 * Topic : Where variables live in memory: TEXT, DATA/BSS (static), HEAP, STACK.
 *
 *   High address  +------------------+
 *                 |      STACK       |  local variables, function calls (grows DOWN)
 *                 |        |         |
 *                 |        v         |
 *                 |                  |
 *                 |        ^         |
 *                 |        |         |
 *                 |       HEAP       |  malloc()/free() memory (grows UP)
 *                 +------------------+
 *                 |   BSS / DATA     |  global and static variables
 *                 +------------------+
 *   Low address   |  TEXT / RODATA   |  compiled code + read-only data (string literals)
 *                 +------------------+
 *
 * The exact addresses change every run (ASLR security feature) - that is normal.
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc, free */

int global_counter = 5;       /* DATA segment: initialised global           */
int global_zero;              /* BSS  segment: uninitialised global (= 0)   */

void show_stack_growth(int depth)
{
    int local = depth;        /* every call gets its OWN copy on the stack  */
    printf("  depth %d : local variable at %p\n", depth, (void *)&local);
    if (depth < 3)
        show_stack_growth(depth + 1);   /* deeper call -> (usually) lower address */
}

int main(void)
{
    static int static_local = 10;          /* static: lives in DATA, not on stack */
    int stack_var = 20;                    /* normal local: lives on the STACK    */
    int *heap_var = malloc(sizeof(int));   /* asks the HEAP for 4 bytes           */

    if (heap_var == NULL) {                /* malloc can fail -> always check     */
        printf("malloc failed\n");
        return 1;
    }
    *heap_var = 30;

    /* (Code addresses are function pointers; printing them with %p is not
       portable C, so we show a string literal, which lives right next to the
       code in the read-only part of memory.) */
    printf("RODATA: string literal       at %p\n", (void *)"hello");
    printf("DATA  : global_counter       at %p\n", (void *)&global_counter);
    printf("BSS   : global_zero (=%d)     at %p\n", global_zero, (void *)&global_zero);
    printf("DATA  : static_local         at %p\n", (void *)&static_local);
    printf("HEAP  : *heap_var            at %p\n", (void *)heap_var);
    printf("STACK : stack_var            at %p\n", (void *)&stack_var);

    printf("\nStack frames of recursive calls:\n");
    show_stack_growth(1);

    free(heap_var);    /* give heap memory back. Stack memory is freed automatically. */
    return 0;
}
