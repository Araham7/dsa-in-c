/* সমস্যা 11: (a) পয়েন্টার দিয়ে src-কে dst-এ কপি করো।
 *             (b) src-কে dst-এ উল্টো ক্রমে কপি করো।
 *             (c) অ্যারের নতুন হিপ কপি ফেরত দাও (কলার মুক্ত করে)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void copy(int *dst, const int *src, int n)
{
    while (n-- > 0)
        *dst++ = *src++;              /* একটা কপি করো, দুটোই এগোও */
}

void copy_reverse(int *dst, const int *src, int n)
{
    const int *s = src + n - 1;       /* শেষ উৎস এলিমেন্ট থেকে শুরু */
    for (int i = 0; i < n; i++)
        *dst++ = *s--;
}

int *duplicate(const int *src, int n)
{
    int *d = malloc(n * sizeof *d);
    if (d != NULL)
        copy(d, src, n);
    return d;                         /* malloc ব্যর্থ হলে NULL */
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
    free(heap);                       /* আমরা মালিক -> আমরাই মুক্ত করি */
    printf("p11 OK\n");
    return 0;
}
