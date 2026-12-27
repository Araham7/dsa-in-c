/* Problem 26: qsort se strings ka array (char *names[]) alphabetically sort karo.
 *             Phir length se sort karo (barabari par alphabetical).
 *
 * Mushkil hissa: qsort ELEMENTS KE POINTERS deta hai. Har element ek
 * 'const char *' hai, isliye comparator ko 'const char **' milta hai (void* ke roop mein).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

int cmp_alpha(const void *a, const void *b)
{
    const char *s1 = *(const char *const *)a;   /* ek level kholo */
    const char *s2 = *(const char *const *)b;
    return strcmp(s1, s2);
}

int cmp_length(const void *a, const void *b)
{
    const char *s1 = *(const char *const *)a;
    const char *s2 = *(const char *const *)b;
    size_t l1 = strlen(s1), l2 = strlen(s2);
    if (l1 != l2) return (l1 > l2) - (l1 < l2);
    return strcmp(s1, s2);                      /* barabari todne wala */
}

int main(void)
{
    const char *names[] = {"ravi", "amit", "zoya", "bo", "chandrakant", "eva"};
    int n = sizeof names / sizeof names[0];

    qsort(names, n, sizeof names[0], cmp_alpha);
    for (int i = 0; i < n; i++) printf("%s ", names[i]);
    printf("\n");
    assert(strcmp(names[0], "amit") == 0 && strcmp(names[n - 1], "zoya") == 0);

    qsort(names, n, sizeof names[0], cmp_length);
    for (int i = 0; i < n; i++) printf("%s ", names[i]);
    printf("\n");
    assert(strcmp(names[0], "bo") == 0 && strcmp(names[1], "eva") == 0);
    assert(strcmp(names[n - 1], "chandrakant") == 0);
    printf("p26 OK\n");
    return 0;
}
