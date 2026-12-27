/* Problem 11: (a) pointers se src ko dst mein copy karo.
 *             (b) src ko dst mein ULTE kram mein copy karo.
 *             (c) array ki NAYI heap copy return karo (caller free karta hai).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void copy(int *dst, const int *src, int n)
{
    while (n-- > 0)
        *dst++ = *src++;              /* ek copy karo, dono aage badhao */
}

void copy_reverse(int *dst, const int *src, int n)
{
    const int *s = src + n - 1;       /* aakhri source element se shuru */
    for (int i = 0; i < n; i++)
        *dst++ = *s--;
}

int *duplicate(const int *src, int n)
{
    int *d = malloc(n * sizeof *d);
    if (d != NULL)
        copy(d, src, n);
    return d;                         /* malloc fail ho to NULL */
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
    free(heap);                       /* hum maalik hain -> hum free karte hain */
    printf("p11 OK\n");
    return 0;
}
