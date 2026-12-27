/*
 * 13_dynamic_memory.c
 * -------------------
 * Topic : malloc, calloc, realloc, free.
 *
 *   malloc(bytes)          -> bina initialise memory (kachra values)
 *   calloc(count, size)    -> ZERO set ki hui memory
 *   realloc(ptr, newbytes) -> size badlo; block naye address par KHISAK sakta hai
 *   free(ptr)              -> memory wapas; ptr dangling ban jaata hai -> NULL set karo
 *
 * Sab failure par NULL return karte hain. HAMESHA check karo.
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

    /* --- malloc: BYTES mein size = count * sizeof(element) --- */
    int *a = malloc(n * sizeof *a);   /* 'sizeof *a' type badalne par bhi sahi rehta hai */
    if (a == NULL) { perror("malloc"); return 1; }
    for (int i = 0; i < n; i++) a[i] = i * i;   /* khud initialise karna padega */
    print("malloc + filled:", a, n);

    /* --- calloc: zero se bhari --- */
    int *b = calloc(n, sizeof *b);
    if (b == NULL) { perror("calloc"); free(a); return 1; }
    print("calloc (zeros):", b, n);

    /* --- realloc: 'a' ko 5 se 10 ints tak badhao ---
       TEMP pointer use karo. realloc fail ho to NULL return karta hai par purana block
       abhi bhi valid hai; seedha a = realloc(a, ...) likhne se wo leak ho jaata. */
    int new_n = 10;
    int *tmp = realloc(a, new_n * sizeof *a);
    if (tmp == NULL) { perror("realloc"); free(a); free(b); return 1; }
    a = tmp;
    for (int i = n; i < new_n; i++) a[i] = -1;  /* naya hissa bina initialise hai */
    print("after realloc to 10:", a, new_n);

    /* realloc CHHOTA bhi kar sakta hai */
    tmp = realloc(a, 3 * sizeof *a);
    if (tmp != NULL) a = tmp;
    print("after shrink to 3:", a, 3);

    /* --- free --- */
    free(a);
    a = NULL;       /* free ke baad galti se use hone se bachata hai */
    free(b);
    b = NULL;
    free(NULL);     /* free(NULL) jaayaz hai aur kuch nahi karta */

    /* Ek single struct jaisa object allocate karo */
    double *pd = malloc(sizeof *pd);
    if (pd) {
        *pd = 2.5;
        printf("single double on heap = %.1f\n", *pd);
        free(pd);
    }
    return 0;
}
