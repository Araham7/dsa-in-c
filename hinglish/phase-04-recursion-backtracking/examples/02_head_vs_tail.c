/*
 * 02_head_vs_tail.c
 * -----------------
 * Topic : Recursive call ke hisaab se kaam KAHAN rakhte ho, isse kram badalta hai.
 *
 *   print_down(n): PEHLE n print, phir recurse     -> n, n-1, ..., 1   ("tail" position)
 *   print_up(n)  : PEHLE recurse, phir n print     -> 1, 2, ..., n     ("head" position)
 *
 * print_up mein, har call stack par tab tak intezaar karti hai jab tak gehri calls khatam na hon,
 * phir WAPAS UPAR aate hue print karti hai. Ye "wapas aate hue kaam" hi
 * recursion se cheezein ulatne ke peeche ka mukhya idea hai.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

void print_down(int n)
{
    if (n == 0) return;          /* base case */
    printf("%d ", n);            /* call se PEHLE kaam */
    print_down(n - 1);
}

void print_up(int n)
{
    if (n == 0) return;
    print_up(n - 1);
    printf("%d ", n);            /* call ke BAAD kaam (wapas aate hue) */
}

/* bina kisi loop ya index variable ke string ulta print karo */
void print_reverse(const char *s)
{
    if (*s == '\0') return;
    print_reverse(s + 1);        /* pehle baaki ulta print karo ... */
    putchar(*s);                 /* ... phir ye character */
}

/* print karne ki jagah buffer mein banao, taaki test kar sakein */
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
