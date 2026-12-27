/*
 * 09_double_pointers.c
 * --------------------
 * Topic : Pointer to pointer (int **). Tab chahiye jab ek FUNCTION ko badalna ho
 *         ki CALLER ka pointer kahan point kare (linked lists mein bahut aam:
 *         head badalna).
 *
 *     x           p            pp
 *   +----+     +------+     +------+
 *   | 5  | <-- | &x   | <-- | &p   |
 *   +----+     +------+     +------+
 *   **pp == *p == x == 5
 */

#include <stdio.h>
#include <stdlib.h>

/* GALAT: 'ptr' caller ke pointer ki copy hai. malloc ka result kho jaata hai
   aur caller ka pointer NULL hi rehta hai. (Leak se bachne ke liye hum yahan free karte hain.) */
void allocate_wrong(int *ptr)
{
    ptr = malloc(sizeof(int));
    if (ptr) {
        *ptr = 99;
        free(ptr);
    }
}

/* SAHI: hamein caller ke pointer ka ADDRESS milta hai, isliye hum use badal sakte hain. */
int allocate_right(int **ptr)
{
    *ptr = malloc(sizeof(int));    /* *ptr HI caller ka pointer hai */
    if (*ptr == NULL)
        return 0;                  /* failure batao */
    **ptr = 99;                    /* wo int jis par ye point karta hai */
    return 1;
}

/* Do pointers swap karo (unki values nahi jin par wo point karte hain) */
void swap_pointers(int **a, int **b)
{
    int *t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    int x = 5;
    int *p = &x;
    int **pp = &p;

    printf("x=%d  *p=%d  **pp=%d\n", x, *p, **pp);
    **pp = 50;                         /* do level se x badalta hai */
    printf("after **pp = 50, x = %d\n", x);

    int *a = NULL;
    allocate_wrong(a);
    printf("after allocate_wrong, a is %s\n", a == NULL ? "still NULL" : "set");

    if (allocate_right(&a))
        printf("after allocate_right, *a = %d\n", *a);
    free(a);

    int m = 1, n = 2;
    int *pm = &m, *pn = &n;
    swap_pointers(&pm, &pn);
    printf("after swap_pointers: *pm=%d *pn=%d (m=%d n=%d unchanged)\n", *pm, *pn, m, n);

    /* main(int argc, char **argv) ka argv bhi char** hai :
       strings ke pointers ka array. */
    const char *words[] = {"tree", "graph", "heap"};
    const char **w = words;            /* pehle char* ka pointer */
    for (int i = 0; i < 3; i++)
        printf("words[%d] = %s\n", i, *(w + i));
    return 0;
}
