/* সমস্যা 37: Pancake sorting। একমাত্র অনুমত অপারেশন flip(k): প্রথম k-টি
 *             উপাদান উল্টাও (k-তম pancake-এর নিচে খুন্তি)।
 *             সর্বোচ্চ 2n flip-এ sort করো; flip লিখে রাখো।
 * size = n থেকে 2 পর্যন্ত কমিয়ে:
 *   প্রথম 'size'-টি উপাদানে বৃহত্তমের index m খোঁজো
 *   flip(m + 1)  -> তাকে ওপরে আনে
 *   flip(size)   -> তাকে unsorted অংশের নিচে পাঠায়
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
        if (m == size - 1) continue;                  /* আগেই নিচে */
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
        for (int i = 0; i < f; i++) flip(c, flips[i]);          /* flip আবার চালালে কপি sort হয় */
        assert(memcmp(b, c, n * sizeof(int)) == 0);
    }
    printf("p37 OK\n");
    return 0;
}
