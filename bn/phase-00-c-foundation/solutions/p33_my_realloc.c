/* সমস্যা 33: শুধু malloc, memcpy আর free দিয়ে my_realloc(ptr, old_size, new_size)
 *             লেখো। আসল realloc-এর মতো আচরণ:
 *               - ptr == NULL      -> malloc(new_size)-এর মতো
 *               - new_size == 0    -> ptr মুক্ত করে, NULL ফেরত
 *               - min(old, new) বাইট কপি করো
 *               - ব্যর্থ হলে NULL ফেরত দাও, ptr ছুঁয়ো না
 * (আসল realloc পুরোনো আকার ভেতর থেকে জানে; আমাদের বলে দিতে হয়।)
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
    if (fresh == NULL) return NULL;                   /* পুরোনো ব্লক এখনো বৈধ */
    memcpy(fresh, ptr, old_size < new_size ? old_size : new_size);
    free(ptr);
    return fresh;
}

int main(void)
{
    int *a = my_realloc(NULL, 0, 3 * sizeof(int));   /* malloc-এর মতো */
    assert(a);
    a[0] = 1; a[1] = 2; a[2] = 3;

    int *b = my_realloc(a, 3 * sizeof(int), 6 * sizeof(int));  /* বাড়াও */
    assert(b && b[0] == 1 && b[2] == 3);
    b[5] = 99;

    int *c = my_realloc(b, 6 * sizeof(int), 2 * sizeof(int));  /* কমাও */
    assert(c && c[1] == 2);

    assert(my_realloc(c, 2 * sizeof(int), 0) == NULL);         /* মুক্ত করে */
    printf("p33 OK\n");
    return 0;
}
