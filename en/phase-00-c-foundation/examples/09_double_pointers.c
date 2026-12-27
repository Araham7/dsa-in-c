/*
 * 09_double_pointers.c
 * --------------------
 * Topic : Pointer to pointer (int **). Needed when a FUNCTION must change
 *         where the CALLER's pointer points (very common in linked lists:
 *         changing the head).
 *
 *     x           p            pp
 *   +----+     +------+     +------+
 *   | 5  | <-- | &x   | <-- | &p   |
 *   +----+     +------+     +------+
 *   **pp == *p == x == 5
 */

#include <stdio.h>
#include <stdlib.h>

/* WRONG: 'ptr' is a copy of the caller's pointer. malloc result is lost
   and the caller's pointer stays NULL. (We free it here to avoid a leak.) */
void allocate_wrong(int *ptr)
{
    ptr = malloc(sizeof(int));
    if (ptr) {
        *ptr = 99;
        free(ptr);
    }
}

/* RIGHT: we get the ADDRESS of the caller's pointer, so we can change it. */
int allocate_right(int **ptr)
{
    *ptr = malloc(sizeof(int));    /* *ptr IS the caller's pointer */
    if (*ptr == NULL)
        return 0;                  /* report failure */
    **ptr = 99;                    /* the int it points to */
    return 1;
}

/* Swap two pointers (not the values they point to) */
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
    **pp = 50;                         /* changes x through two levels */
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

    /* argv in main(int argc, char **argv) is also a char** :
       an array of pointers to strings. */
    const char *words[] = {"tree", "graph", "heap"};
    const char **w = words;            /* pointer to first char* */
    for (int i = 0; i < 3; i++)
        printf("words[%d] = %s\n", i, *(w + i));
    return 0;
}
