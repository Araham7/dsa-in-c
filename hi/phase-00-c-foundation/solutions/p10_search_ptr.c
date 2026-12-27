/* प्रश्न 10: लीनियर सर्च जो पहले मिलते एलिमेंट का पॉइंटर लौटाए,
 *             या न मिले तो NULL। इससे मान बदलें।
 * समय O(n)
 */
#include <stdio.h>
#include <assert.h>
#include <stddef.h>

int *find(int *arr, int n, int key)
{
    for (int *p = arr; p < arr + n; p++)
        if (*p == key)
            return p;          /* मेल का एड्रेस */
    return NULL;               /* नहीं मिला */
}

int main(void)
{
    int a[] = {4, 7, 1, 7, 9};
    int *hit = find(a, 5, 7);
    assert(hit == &a[1]);                 /* पहली बार आना */
    printf("found 7 at index %td\n", hit - a);   /* पॉइंटर का अंतर = इंडेक्स */
    *hit = 70;                            /* लौटे पॉइंटर से बदलें */
    assert(a[1] == 70 && a[3] == 7);

    assert(find(a, 5, 100) == NULL);
    printf("p10 OK\n");
    return 0;
}
