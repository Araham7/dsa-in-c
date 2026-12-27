/* সমস্যা 35: জেনেরিক for_each(base, n, size, fn) যা যেকোনো টাইপের
 *             প্রতিটি এলিমেন্টের ঠিকানায় fn ডাকে। এটা দিয়ে int প্রিন্ট,
 *             double প্রিন্ট, আর প্রতিটি int নিজের জায়গায় দ্বিগুণ করো।
 */
#include <stdio.h>
#include <assert.h>

void for_each(void *base, size_t n, size_t size, void (*fn)(void *))
{
    char *p = base;                     /* char* যাতে বাইট ধরে এগোনো যায় */
    for (size_t i = 0; i < n; i++)
        fn(p + i * size);               /* এলিমেন্ট i-এর ঠিকানা */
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
