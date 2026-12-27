/*
 * 15_radix_sort.c
 * ---------------
 * বিষয় : Radix sort (LSD = সবচেয়ে কম গুরুত্বপূর্ণ অঙ্ক আগে)।
 *
 * শেষ অঙ্ক দিয়ে sort করো, তারপর শেষের আগেরটা দিয়ে, ..., প্রতিটি অঙ্কে STABLE counting
 * sort ব্যবহার করে। Stability-ই আগের অঙ্কের ক্রম রাখে।
 *
 *   [170 45 75 90 802 24 2 66]
 *   by 1s  : 170 90 802 2 24 45 75 66
 *   by 10s : 802 2 24 45 66 170 75 90
 *   by 100s: 2 24 45 66 75 90 170 802
 *
 * এখানে ভিত্তি 256 ব্যবহার করি (প্রতি পাসে একটি বাইট): 32-bit key-তে 4টি পাস, O(4(n + 256))।
 * ঋণাত্মক সংখ্যা: sign বিট উল্টাও যাতে ধনাত্মকের আগে আসে।
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "sort_check.h"

void radix_sort(int *a, int n)
{
    if (n < 2) return;
    uint32_t *x = malloc(n * sizeof *x), *tmp = malloc(n * sizeof *tmp);
    if (!x || !tmp) { free(x); free(tmp); return; }
    for (int i = 0; i < n; i++) x[i] = (uint32_t)a[i] ^ 0x80000000u;   /* sign বিট উল্টাও */
    for (int shift = 0; shift < 32; shift += 8) {
        int count[257] = {0};
        for (int i = 0; i < n; i++) count[((x[i] >> shift) & 0xFF) + 1]++;
        for (int d = 0; d < 256; d++) count[d + 1] += count[d];      /* প্রতিটি বাইট-মানের শুরুর index */
        for (int i = 0; i < n; i++) tmp[count[(x[i] >> shift) & 0xFF]++] = x[i];   /* stable */
        uint32_t *t = x; x = tmp; tmp = t;                           /* buffer অদলবদল করো */
    }
    for (int i = 0; i < n; i++) a[i] = (int)(x[i] ^ 0x80000000u);
    free(x); free(tmp);
}

int main(void)
{
    int demo[] = {170, 45, 75, 90, 802, 24, 2, 66, -5, -170};
    radix_sort(demo, 10);
    for (int i = 0; i < 10; i++) printf("%d ", demo[i]);
    printf("\n");
    for (int t = 0; t < 200; t++) {
        int n = sc_rand(0, 3000), a[3000], b[3000];
        for (int i = 0; i < n; i++) a[i] = b[i] = sc_rand(-2000000000, 2000000000);
        radix_sort(b, n);
        assert(sc_same_as_qsort(a, b, n));
    }
    return 0;
}
