/* সমস্যা 10: লিনিয়ার সার্চ যা প্রথম মেলা এলিমেন্টের পয়েন্টার ফেরত দেয়,
 *             না পেলে NULL। এটা দিয়ে মান বদলাও।
 * সময় O(n)
 */
#include <stdio.h>
#include <assert.h>
#include <stddef.h>

int *find(int *arr, int n, int key)
{
    for (int *p = arr; p < arr + n; p++)
        if (*p == key)
            return p;          /* মিলের ঠিকানা */
    return NULL;               /* পাওয়া যায়নি */
}

int main(void)
{
    int a[] = {4, 7, 1, 7, 9};
    int *hit = find(a, 5, 7);
    assert(hit == &a[1]);                 /* প্রথম উপস্থিতি */
    printf("found 7 at index %td\n", hit - a);   /* পয়েন্টারের পার্থক্য = ইনডেক্স */
    *hit = 70;                            /* ফেরত পয়েন্টার দিয়ে বদলাও */
    assert(a[1] == 70 && a[3] == 7);

    assert(find(a, 5, 100) == NULL);
    printf("p10 OK\n");
    return 0;
}
