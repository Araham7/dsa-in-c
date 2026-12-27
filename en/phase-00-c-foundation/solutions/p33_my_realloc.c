/* Problem 33: Write my_realloc(ptr, old_size, new_size) using only
 *             malloc, memcpy and free. Match real realloc behaviour:
 *               - ptr == NULL      -> acts like malloc(new_size)
 *               - new_size == 0    -> frees ptr, returns NULL
 *               - copy min(old, new) bytes
 *               - on failure return NULL and leave ptr untouched
 * (Real realloc knows the old size internally; we must be told it.)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void *my_realloc(void *ptr, size_t old_size, size_t new_size)
{
    if (ptr == NULL) return malloc(new_size);
    if (new_size == 0) { free(ptr); return NULL; }
    void *fresh = malloc(new_size);
    if (fresh == NULL) return NULL;                   /* old block still valid */
    memcpy(fresh, ptr, old_size < new_size ? old_size : new_size);
    free(ptr);
    return fresh;
}

int main(void)
{
    int *a = my_realloc(NULL, 0, 3 * sizeof(int));   /* like malloc */
    assert(a);
    a[0] = 1; a[1] = 2; a[2] = 3;

    int *b = my_realloc(a, 3 * sizeof(int), 6 * sizeof(int));  /* grow */
    assert(b && b[0] == 1 && b[2] == 3);
    b[5] = 99;

    int *c = my_realloc(b, 6 * sizeof(int), 2 * sizeof(int));  /* shrink */
    assert(c && c[1] == 2);

    assert(my_realloc(c, 2 * sizeof(int), 0) == NULL);         /* frees */
    printf("p33 OK\n");
    return 0;
}
