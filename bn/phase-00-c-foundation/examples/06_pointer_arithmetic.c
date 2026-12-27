/*
 * 06_pointer_arithmetic.c
 * -----------------------
 * বিষয় : পয়েন্টারে n যোগ করলে সেটা (n * sizeof(element)) বাইট সরে, n বাইট নয়।
 *
 *   int arr[4] = {10, 20, 30, 40};   (int = 4 bytes)
 *
 *   address:  1000   1004   1008   1012
 *            +------+------+------+------+
 *            |  10  |  20  |  30  |  40  |
 *            +------+------+------+------+
 *               ^      ^
 *               p     p+1   (p+1 ঠিকানা 1004, 1001 নয়)
 */

#include <stdio.h>
#include <stddef.h>   /* ptrdiff_t */

int main(void)
{
    int arr[4] = {10, 20, 30, 40};
    int *p = arr;                  /* অ্যারের নাম = প্রথম এলিমেন্টের ঠিকানা */

    for (int i = 0; i < 4; i++) {
        /* *(p + i) ঠিক p[i] আর arr[i]-এর সমান */
        printf("p+%d = %p  *(p+%d) = %d\n", i, (void *)(p + i), i, *(p + i));
    }

    /* ++ পয়েন্টারকে পরের এলিমেন্টে নেয় */
    int *walker = arr;
    int *end    = arr + 4;         /* শেষ এলিমেন্টের এক ঘর পরে (এখানে নির্দেশ করা যায়, পড়া যায় না) */
    printf("\nWalking with a pointer: ");
    while (walker < end) {         /* একই অ্যারের পয়েন্টার তুলনা করা যায় */
        printf("%d ", *walker);
        walker++;
    }
    printf("\n");

    /* দুটি পয়েন্টার বিয়োগ করলে মাঝের এলিমেন্টের সংখ্যা পাওয়া যায় */
    int *a = &arr[3];
    int *b = &arr[0];
    ptrdiff_t gap = a - b;         /* ptrdiff_t সঠিক টাইপ; %td দিয়ে প্রিন্ট করো */
    printf("&arr[3] - &arr[0] = %td elements\n", gap);

    /* একই পাটিগণিত char-এ 1 বাইট সরায়, double-এ 8 বাইট */
    char   cs[2];
    double ds[2];
    printf("char  step = %td byte(s)\n", (char *)(cs + 1) - (char *)cs);
    printf("double step = %td byte(s)\n", (char *)(ds + 1) - (char *)ds);

    /* **p++ বনাম (*p)++ : একটি চিরাচরিত বিভ্রান্তি */
    int v[3] = {1, 5, 9};
    int *q = v;
    int first = *q++;   /* *q (1) পড়ো, তারপর q-কে v[1]-এ সরাও  */
    (*q)++;             /* মান v[1] বাড়াও: 5 -> 6  */
    printf("first=%d, v = {%d, %d, %d}\n", first, v[0], v[1], v[2]);
    return 0;
}
