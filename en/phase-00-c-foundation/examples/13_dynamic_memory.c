/*
 * 13_dynamic_memory.c
 * -------------------
 * Topic : malloc, calloc, realloc, free.
 *
 *   malloc(bytes)          -> uninitialised memory (garbage values)
 *   calloc(count, size)    -> memory set to ZERO
 *   realloc(ptr, newbytes) -> resize; may MOVE the block to a new address
 *   free(ptr)              -> return memory; ptr becomes dangling -> set to NULL
 *
 * All return NULL on failure. ALWAYS check.
 */

#include <stdio.h>
#include <stdlib.h>

void print(const char *label, const int *a, int n)
{
    printf("%-22s", label);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int n = 5;

    /* --- malloc: size in BYTES = count * sizeof(element) --- */
    int *a = malloc(n * sizeof *a);   /* 'sizeof *a' stays correct if the type changes */
    if (a == NULL) { perror("malloc"); return 1; }
    for (int i = 0; i < n; i++) a[i] = i * i;   /* must initialise ourselves */
    print("malloc + filled:", a, n);

    /* --- calloc: zero filled --- */
    int *b = calloc(n, sizeof *b);
    if (b == NULL) { perror("calloc"); free(a); return 1; }
    print("calloc (zeros):", b, n);

    /* --- realloc: grow 'a' from 5 to 10 ints ---
       Use a TEMP pointer. If realloc fails it returns NULL but the old block
       is still valid; writing a = realloc(a, ...) directly would leak it. */
    int new_n = 10;
    int *tmp = realloc(a, new_n * sizeof *a);
    if (tmp == NULL) { perror("realloc"); free(a); free(b); return 1; }
    a = tmp;
    for (int i = n; i < new_n; i++) a[i] = -1;  /* new part is uninitialised */
    print("after realloc to 10:", a, new_n);

    /* realloc can also SHRINK */
    tmp = realloc(a, 3 * sizeof *a);
    if (tmp != NULL) a = tmp;
    print("after shrink to 3:", a, 3);

    /* --- free --- */
    free(a);
    a = NULL;       /* avoids accidental use after free */
    free(b);
    b = NULL;
    free(NULL);     /* free(NULL) is legal and does nothing */

    /* Allocate a single struct-like object */
    double *pd = malloc(sizeof *pd);
    if (pd) {
        *pd = 2.5;
        printf("single double on heap = %.1f\n", *pd);
        free(pd);
    }
    return 0;
}
