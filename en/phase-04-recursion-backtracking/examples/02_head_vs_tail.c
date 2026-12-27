/*
 * 02_head_vs_tail.c
 * -----------------
 * Topic : WHERE you put the work relative to the recursive call changes the order.
 *
 *   print_down(n): print n FIRST, then recurse     -> n, n-1, ..., 1   ("tail" position)
 *   print_up(n)  : recurse FIRST, then print n     -> 1, 2, ..., n     ("head" position)
 *
 * In print_up, every call waits on the stack until the deeper calls finish,
 * then prints on the way BACK UP. This "work on the way back" is the key idea
 * behind reversing things with recursion.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

void print_down(int n)
{
    if (n == 0) return;          /* base case */
    printf("%d ", n);            /* work BEFORE the call */
    print_down(n - 1);
}

void print_up(int n)
{
    if (n == 0) return;
    print_up(n - 1);
    printf("%d ", n);            /* work AFTER the call (on the way back) */
}

/* print a string backwards without any loop or index variable */
void print_reverse(const char *s)
{
    if (*s == '\0') return;
    print_reverse(s + 1);        /* first print the rest reversed ... */
    putchar(*s);                 /* ... then this character */
}

/* build into a buffer instead of printing, so we can test it */
void reverse_into(const char *s, char *out, int *k)
{
    if (*s == '\0') return;
    reverse_into(s + 1, out, k);
    out[(*k)++] = *s;
}

int main(void)
{
    printf("print_down(5): "); print_down(5); printf("\n");
    printf("print_up(5)  : "); print_up(5);   printf("\n");
    printf("reverse of \"recursion\": "); print_reverse("recursion"); printf("\n");

    char out[32];
    int k = 0;
    reverse_into("stack", out, &k);
    out[k] = '\0';
    assert(strcmp(out, "kcats") == 0);
    return 0;
}
