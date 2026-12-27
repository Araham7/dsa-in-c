/* Problem 33: Sirf malloc, memcpy aur free se my_realloc(ptr, old_size, new_size)
 *             likho. Asli realloc jaisa bartav:
 *               - ptr == NULL      -> malloc(new_size) jaisa
 *               - new_size == 0    -> ptr free karta hai, NULL return
 *               - min(old, new) bytes copy karo
 *               - failure par NULL return karo aur ptr ko mat chhuo
 * (Asli realloc purana size andar se jaanta hai; hamein batana padta hai.)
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
    if (fresh == NULL) return NULL;                   /* purana block abhi bhi valid */
    memcpy(fresh, ptr, old_size < new_size ? old_size : new_size);
    free(ptr);
    return fresh;
}

int main(void)
{
    int *a = my_realloc(NULL, 0, 3 * sizeof(int));   /* malloc jaisa */
    assert(a);
    a[0] = 1; a[1] = 2; a[2] = 3;

    int *b = my_realloc(a, 3 * sizeof(int), 6 * sizeof(int));  /* badhao */
    assert(b && b[0] == 1 && b[2] == 3);
    b[5] = 99;

    int *c = my_realloc(b, 6 * sizeof(int), 2 * sizeof(int));  /* ghatao */
    assert(c && c[1] == 2);

    assert(my_realloc(c, 2 * sizeof(int), 0) == NULL);         /* free karta hai */
    printf("p33 OK\n");
    return 0;
}
