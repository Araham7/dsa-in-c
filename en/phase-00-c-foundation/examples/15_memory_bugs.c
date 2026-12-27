/*
 * 15_memory_bugs.c
 * ----------------
 * Topic : The most common memory bugs in C, and how to AVOID them.
 *
 * This file runs SAFELY. Each bug is shown as a commented "BAD" version
 * followed by the "GOOD" version that actually runs.
 * Try un-commenting a BAD line and run under valgrind:
 *     gcc -g 15_memory_bugs.c -o bugs && valgrind --leak-check=full ./bugs
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* BUG 1: returning address of a LOCAL variable (it dies when function returns) */
/*
int *bad_make_number(void) {
    int x = 42;
    return &x;              // dangling pointer: x no longer exists
}
*/
int *good_make_number(void)
{
    int *x = malloc(sizeof *x);   /* heap memory survives the return */
    if (x) *x = 42;
    return x;                     /* caller must free it */
}

int main(void)
{
    /* BUG 1 fixed */
    int *num = good_make_number();
    if (num) { printf("1. number from heap = %d\n", *num); free(num); }

    /* BUG 2: MEMORY LEAK - losing the only pointer to a block
       BAD:  int *p = malloc(100); p = malloc(200);   // first 100 bytes lost forever */
    int *p = malloc(100);
    free(p);                      /* GOOD: free before reusing the pointer */
    p = malloc(200);
    free(p);
    printf("2. no leak: freed before re-assigning\n");

    /* BUG 3: USE AFTER FREE
       BAD:  free(q); printf("%d", *q);
       GOOD: set to NULL after free and check before use */
    int *q = malloc(sizeof *q);
    if (q) *q = 7;
    free(q);
    q = NULL;
    if (q != NULL) printf("%d\n", *q);
    printf("3. q set to NULL after free, so it is never used by mistake\n");

    /* BUG 4: DOUBLE FREE
       BAD:  free(r); free(r);   // crash / heap corruption
       GOOD: free(r); r = NULL; free(r);   // free(NULL) is harmless */
    int *r = malloc(sizeof *r);
    free(r);
    r = NULL;
    free(r);
    printf("4. second free was on NULL -> harmless\n");

    /* BUG 5: BUFFER OVERFLOW (writing past the end)
       BAD:  char s[5]; strcpy(s, "Hello");   // needs 6 bytes ('\0')!
       GOOD: allocate length + 1 */
    const char *word = "Hello";
    char *s = malloc(strlen(word) + 1);
    if (s) { strcpy(s, word); printf("5. copied safely: %s\n", s); free(s); }

    /* BUG 6: OFF-BY-ONE in loops
       BAD:  for (i = 0; i <= n; i++) a[i] = 0;   // touches a[n]
       GOOD: i < n */
    int a[5];
    for (int i = 0; i < 5; i++) a[i] = i;
    printf("6. last valid index is n-1 = %d\n", a[4]);

    /* BUG 7: UNINITIALISED memory (malloc gives garbage)
       GOOD: use calloc or set values yourself */
    int *z = calloc(3, sizeof *z);
    if (z) { printf("7. calloc gave %d %d %d\n", z[0], z[1], z[2]); free(z); }

    /* BUG 8: dereferencing NULL (when malloc fails or list is empty)
       GOOD: always check   if (ptr != NULL) ...  */
    printf("8. always check pointers against NULL before using them\n");
    return 0;
}
