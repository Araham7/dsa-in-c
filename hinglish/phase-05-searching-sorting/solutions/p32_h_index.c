/* Problem 32: H-index: sabse bada h aisa ki researcher ke paas kam se kam h
 *             papers hon jinmein har ek ke >= h citations hon.   [3,0,6,1,5] -> 3
 * (a) GHATTE kram mein sort; h = woh positions i jinmein c[i] >= i + 1.   O(n log n)
 * (b) counting sort idea: n se zyada citations n gine jaate hain (bucket n).     O(n)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "sort_check.h"

static int desc(const void *x, const void *y) { return sc_cmp(y, x); }

int h_sort(int *c, int n)
{
    qsort(c, n, sizeof *c, desc);
    int h = 0;
    while (h < n && c[h] >= h + 1) h++;
    return h;
}

int h_count(const int *c, int n)
{
    int *bucket = calloc(n + 1, sizeof *bucket);
    if (!bucket) return -1;
    for (int i = 0; i < n; i++) bucket[c[i] > n ? n : c[i]]++;
    int papers = 0, h = 0;
    for (int k = n; k >= 0; k--) {                  /* >= k citations wale papers */
        papers += bucket[k];
        if (papers >= k) { h = k; break; }
    }
    free(bucket);
    return h;
}

int main(void)
{
    int a[] = {3, 0, 6, 1, 5}, b[5] = {3, 0, 6, 1, 5};
    assert(h_sort(a, 5) == 3 && h_count(b, 5) == 3);
    int r[200], s[200];
    for (int t = 0; t < 400; t++) {
        int n = sc_rand(1, 200);
        for (int i = 0; i < n; i++) s[i] = r[i] = sc_rand(0, 250);
        int want = 0;
        for (int h = 0; h <= n; h++) { int c = 0; for (int i = 0; i < n; i++) c += r[i] >= h; if (c >= h) want = h; }
        assert(h_count(r, n) == want && h_sort(s, n) == want);
    }
    printf("p32 OK\n");
    return 0;
}
