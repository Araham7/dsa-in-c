/*
 * 06_pointer_arithmetic.c
 * -----------------------
 * विषय : पॉइंटर में n जोड़ने से वह (n * sizeof(element)) बाइट खिसकता है, n बाइट नहीं।
 *
 *   int arr[4] = {10, 20, 30, 40};   (int = 4 bytes)
 *
 *   address:  1000   1004   1008   1012
 *            +------+------+------+------+
 *            |  10  |  20  |  30  |  40  |
 *            +------+------+------+------+
 *               ^      ^
 *               p     p+1   (p+1 एड्रेस 1004 है, 1001 नहीं)
 */

#include <stdio.h>
#include <stddef.h>   /* ptrdiff_t */

int main(void)
{
    int arr[4] = {10, 20, 30, 40};
    int *p = arr;                  /* ऐरे का नाम = पहले एलिमेंट का एड्रेस */

    for (int i = 0; i < 4; i++) {
        /* *(p + i) बिल्कुल p[i] और arr[i] के समान है */
        printf("p+%d = %p  *(p+%d) = %d\n", i, (void *)(p + i), i, *(p + i));
    }

    /* ++ पॉइंटर को अगले एलिमेंट पर ले जाता है */
    int *walker = arr;
    int *end    = arr + 4;         /* आख़िरी एलिमेंट से एक आगे (यहाँ इशारा कर सकते हैं, पढ़ नहीं सकते) */
    printf("\nWalking with a pointer: ");
    while (walker < end) {         /* एक ही ऐरे के पॉइंटर की तुलना हो सकती है */
        printf("%d ", *walker);
        walker++;
    }
    printf("\n");

    /* दो पॉइंटर घटाने से उनके बीच एलिमेंटों की संख्या मिलती है */
    int *a = &arr[3];
    int *b = &arr[0];
    ptrdiff_t gap = a - b;         /* ptrdiff_t सही टाइप है; %td से प्रिंट करें */
    printf("&arr[3] - &arr[0] = %td elements\n", gap);

    /* वही अंकगणित char पर 1 बाइट खिसकाता है, double पर 8 बाइट */
    char   cs[2];
    double ds[2];
    printf("char  step = %td byte(s)\n", (char *)(cs + 1) - (char *)cs);
    printf("double step = %td byte(s)\n", (char *)(ds + 1) - (char *)ds);

    /* **p++ बनाम (*p)++ : एक पुरानी उलझन */
    int v[3] = {1, 5, 9};
    int *q = v;
    int first = *q++;   /* *q (1) पढ़ो, फिर q को v[1] पर ले जाओ  */
    (*q)++;             /* मान v[1] बढ़ाओ: 5 -> 6  */
    printf("first=%d, v = {%d, %d, %d}\n", first, v[0], v[1], v[2]);
    return 0;
}
