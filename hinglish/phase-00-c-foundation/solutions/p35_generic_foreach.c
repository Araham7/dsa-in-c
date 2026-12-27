/* Problem 35: Generic for_each(base, n, size, fn) jo KISI BHI type ke
 *             har element ke address par fn bulata hai. Ise ints print karne,
 *             doubles print karne, aur har int ko in place double karne mein use karo.
 */
#include <stdio.h>
#include <assert.h>

void for_each(void *base, size_t n, size_t size, void (*fn)(void *))
{
    char *p = base;                     /* char* taaki bytes ke hisaab se chal sakein */
    for (size_t i = 0; i < n; i++)
        fn(p + i * size);               /* element i ka address */
}

static void print_int(void *e)    { printf("%d ", *(int *)e); }
static void print_double(void *e) { printf("%.2f ", *(double *)e); }
static void double_int(void *e)   { *(int *)e *= 2; }

int main(void)
{
    int a[] = {1, 2, 3, 4};
    double d[] = {0.5, 1.25, 9.0};

    for_each(a, 4, sizeof a[0], print_int);       printf("\n");
    for_each(d, 3, sizeof d[0], print_double);    printf("\n");
    for_each(a, 4, sizeof a[0], double_int);
    for_each(a, 4, sizeof a[0], print_int);       printf("\n");
    assert(a[0] == 2 && a[3] == 8);
    printf("p35 OK\n");
    return 0;
}
