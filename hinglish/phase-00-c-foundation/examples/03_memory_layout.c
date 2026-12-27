/*
 * 03_memory_layout.c
 * ------------------
 * Topic : Variables memory mein kahan rehte hain: TEXT, DATA/BSS (static), HEAP, STACK.
 *
 *   High address  +------------------+
 *                 |      STACK       |  local variables, function calls (NEECHE badhta hai)
 *                 |        |         |
 *                 |        v         |
 *                 |                  |
 *                 |        ^         |
 *                 |        |         |
 *                 |       HEAP       |  malloc()/free() memory (UPAR badhta hai)
 *                 +------------------+
 *                 |   BSS / DATA     |  global aur static variables
 *                 +------------------+
 *   Low address   |  TEXT / RODATA   |  compiled code + sirf-padhne-wala data (string literals)
 *                 +------------------+
 *
 * Har run mein exact addresses badalte hain (ASLR security feature) - ye normal hai.
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc, free */

int global_counter = 5;       /* DATA segment: initialise kiya global           */
int global_zero;              /* BSS  segment: bina initialise kiya global (= 0)   */

void show_stack_growth(int depth)
{
    int local = depth;        /* har call ko stack par APNI copy milti hai  */
    printf("  depth %d : local variable at %p\n", depth, (void *)&local);
    if (depth < 3)
        show_stack_growth(depth + 1);   /* gehra call -> (aam taur par) chhota address */
}

int main(void)
{
    static int static_local = 10;          /* static: DATA mein rehta hai, stack par nahi */
    int stack_var = 20;                    /* normal local: STACK par rehta hai    */
    int *heap_var = malloc(sizeof(int));   /* HEAP se 4 bytes maangta hai           */

    if (heap_var == NULL) {                /* malloc fail ho sakta hai -> hamesha check karo     */
        printf("malloc failed\n");
        return 1;
    }
    *heap_var = 30;

    /* (Code ke addresses function pointers hain; unhe %p se print karna
       portable C nahi hai, isliye hum ek string literal dikhate hain, jo memory ke
       read-only hisse mein code ke bilkul paas rehta hai.) */
    printf("RODATA: string literal       at %p\n", (void *)"hello");
    printf("DATA  : global_counter       at %p\n", (void *)&global_counter);
    printf("BSS   : global_zero (=%d)     at %p\n", global_zero, (void *)&global_zero);
    printf("DATA  : static_local         at %p\n", (void *)&static_local);
    printf("HEAP  : *heap_var            at %p\n", (void *)heap_var);
    printf("STACK : stack_var            at %p\n", (void *)&stack_var);

    printf("\nStack frames of recursive calls:\n");
    show_stack_growth(1);

    free(heap_var);    /* heap memory wapas do. Stack memory apne aap free hoti hai. */
    return 0;
}
