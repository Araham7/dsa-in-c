/* प्रश्न 26: Combination sum II। उम्मीदवारों में डुप्लिकेट हो सकते हैं; हर तत्व
 *             अधिकतम एक बार इस्तेमाल हो सकता है; कोई डुप्लिकेट संयोजन नहीं।
 *   [10,1,2,7,6,1,5], 8 -> [1,1,6] [1,2,5] [1,7] [2,6]
 * अगला start i + 1 (पुनः उपयोग नहीं) और बराबर siblings छोड़ें (i > start && c[i]==c[i-1])।
 * Bitmask brute force + sorted signature से de-duplication के साथ मिलान किया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static int found;
static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

void cs2(const int *c, int n, int start, int rem)
{
    if (rem == 0) { found++; return; }
    for (int i = start; i < n; i++) {
        if (i > start && c[i] == c[i - 1]) continue;   /* डुप्लिकेट sibling */
        if (c[i] > rem) break;
        cs2(c, n, i + 1, rem - c[i]);
    }
}

int main(void)
{
    int a[] = {10, 1, 2, 7, 6, 1, 5};
    qsort(a, 7, sizeof(int), cmp);
    cs2(a, 7, 0, 8);
    assert(found == 4);

    static long long sig[1 << 14];
    for (int t = 0; t < 200; t++) {
        int n = rnd_range(1, 14), c[14], target = rnd_range(1, 20), m = 0;
        for (int i = 0; i < n; i++) c[i] = rnd_range(1, 6);
        qsort(c, n, sizeof(int), cmp);
        for (int mask = 0; mask < (1 << n); mask++) {    /* brute force: signature = हर मान की गिनती */
            int s = 0; long long g = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) { s += c[i]; g += 1LL << (4 * (c[i] - 1)); }
            if (s != target) continue;
            int dup = 0;
            for (int j = 0; j < m; j++) if (sig[j] == g) dup = 1;
            if (!dup) sig[m++] = g;
        }
        found = 0;
        cs2(c, n, 0, target);
        assert(found == m);
    }
    printf("p26 OK\n");
    return 0;
}
