/*
 * 15_radix_sort.c
 * ---------------
 * Topic : Radix sort (LSD = sabse kam significant digit pehle).
 *
 * Aakhri digit se sort karo, phir aakhri se pehle wale se, ..., har digit ke liye STABLE counting
 * sort use karke. Stability hi pichhle digits ka kram bachaati hai.
 *
 *   [170 45 75 90 802 24 2 66]
 *   by 1s  : 170 90 802 2 24 45 75 66
 *   by 10s : 802 2 24 45 66 170 75 90
 *   by 100s: 2 24 45 66 75 90 170 802
 *
 * Yahan hum base 256 use karte hain (har pass mein ek byte): 32-bit keys ke liye 4 passes, O(4(n + 256)).
 * Negative numbers: sign bit palto taaki woh positives se pehle aayein.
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
    for (int i = 0; i < n; i++) x[i] = (uint32_t)a[i] ^ 0x80000000u;   /* sign bit palto */
    for (int shift = 0; shift < 32; shift += 8) {
        int count[257] = {0};
        for (int i = 0; i < n; i++) count[((x[i] >> shift) & 0xFF) + 1]++;
        for (int d = 0; d < 256; d++) count[d + 1] += count[d];      /* har byte value ka shuruaati index */
        for (int i = 0; i < n; i++) tmp[count[(x[i] >> shift) & 0xFF]++] = x[i];   /* stable */
        uint32_t *t = x; x = tmp; tmp = t;                           /* buffers swap karo */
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
