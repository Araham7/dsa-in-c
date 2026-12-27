/* Problem 11: (a) copy src into dst using pointers.
 *             (b) copy src into dst in REVERSE order.
 *             (c) return a NEW heap copy of an array (caller frees).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void copy(int *dst, const int *src, int n)
{
    while (n-- > 0)
        *dst++ = *src++;              /* copy one, advance both */
}

void copy_reverse(int *dst, const int *src, int n)
{
    const int *s = src + n - 1;       /* start from the last source element */
    for (int i = 0; i < n; i++)
        *dst++ = *s--;
}

int *duplicate(const int *src, int n)
{
    int *d = malloc(n * sizeof *d);
    if (d != NULL)
        copy(d, src, n);
    return d;                         /* NULL if malloc failed */
}

int main(void)
{
    int src[] = {1, 2, 3, 4};
    int d1[4], d2[4];
    copy(d1, src, 4);
    copy_reverse(d2, src, 4);
    for (int i = 0; i < 4; i++) {
        assert(d1[i] == src[i]);
        assert(d2[i] == src[3 - i]);
    }
    int *heap = duplicate(src, 4);
    assert(heap != NULL && heap[3] == 4);
    free(heap);                       /* we own it -> we free it */
    printf("p11 OK\n");
    return 0;
}
