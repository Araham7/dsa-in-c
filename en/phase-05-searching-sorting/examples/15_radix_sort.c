/*
 * 15_radix_sort.c
 * ---------------
 * Topic : Radix sort (LSD = least significant digit first).
 *
 * Sort by the last digit, then the second-last, ..., using a STABLE counting
 * sort for each digit. Stability is what keeps the earlier digits' order.
 *
 *   [170 45 75 90 802 24 2 66]
 *   by 1s  : 170 90 802 2 24 45 75 66
 *   by 10s : 802 2 24 45 66 170 75 90
 *   by 100s: 2 24 45 66 75 90 170 802
 *
 * Here we use base 256 (one byte per pass): 4 passes for 32-bit keys, O(4(n + 256)).
 * Negative numbers: flip the sign bit so they order before positives.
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
    for (int i = 0; i < n; i++) x[i] = (uint32_t)a[i] ^ 0x80000000u;   /* flip sign bit */
    for (int shift = 0; shift < 32; shift += 8) {
        int count[257] = {0};
        for (int i = 0; i < n; i++) count[((x[i] >> shift) & 0xFF) + 1]++;
        for (int d = 0; d < 256; d++) count[d + 1] += count[d];      /* starting index of each byte value */
        for (int i = 0; i < n; i++) tmp[count[(x[i] >> shift) & 0xFF]++] = x[i];   /* stable */
        uint32_t *t = x; x = tmp; tmp = t;                           /* swap buffers */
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
