/* प्रश्न 37: Pancake sorting। एकमात्र अनुमत ऑपरेशन flip(k) है: पहले k
 *             तत्व उलटें (k-वें pancake के नीचे spatula)।
 *             अधिकतम 2n flips से sort करें; flips दर्ज करें।
 * size = n से 2 तक घटते हुए:
 *   पहले 'size' तत्वों में सबसे बड़े का index m खोजें
 *   flip(m + 1)  -> उसे ऊपर ले आता है
 *   flip(size)   -> उसे unsorted हिस्से के नीचे भेजता है
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void flip(int *a, int k) { for (int l = 0, r = k - 1; l < r; l++, r--) { int t = a[l]; a[l] = a[r]; a[r] = t; } }

int pancake_sort(int *a, int n, int *flips)
{
    int f = 0;
    for (int size = n; size > 1; size--) {
        int m = 0;
        for (int i = 1; i < size; i++) if (a[i] > a[m]) m = i;
        if (m == size - 1) continue;                  /* पहले से नीचे */
        if (m > 0) { flip(a, m + 1); flips[f++] = m + 1; }
        flip(a, size); flips[f++] = size;
    }
    return f;
}

int main(void)
{
    int a[200], b[200], c[200], flips[400];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 200);
        for (int i = 0; i < n; i++) a[i] = b[i] = c[i] = sc_rand(0, 50);
        int f = pancake_sort(b, n, flips);
        assert(f <= 2 * n && sc_same_as_qsort(a, b, n));
        for (int i = 0; i < f; i++) flip(c, flips[i]);          /* flips दोबारा चलाने से कॉपी sort होती है */
        assert(memcmp(b, c, n * sizeof(int)) == 0);
    }
    printf("p37 OK\n");
    return 0;
}
