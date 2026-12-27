/* प्रश्न 11: (a) पॉइंटर से src को dst में कॉपी करें।
 *             (b) src को dst में उलटे क्रम में कॉपी करें।
 *             (c) ऐरे की नई हीप कॉपी लौटाएँ (कॉलर मुक्त करता है)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void copy(int *dst, const int *src, int n)
{
    while (n-- > 0)
        *dst++ = *src++;              /* एक कॉपी करें, दोनों आगे बढ़ाएँ */
}

void copy_reverse(int *dst, const int *src, int n)
{
    const int *s = src + n - 1;       /* आख़िरी स्रोत एलिमेंट से शुरू */
    for (int i = 0; i < n; i++)
        *dst++ = *s--;
}

int *duplicate(const int *src, int n)
{
    int *d = malloc(n * sizeof *d);
    if (d != NULL)
        copy(d, src, n);
    return d;                         /* malloc विफल हो तो NULL */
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
    free(heap);                       /* हम मालिक हैं -> हम मुक्त करते हैं */
    printf("p11 OK\n");
    return 0;
}
