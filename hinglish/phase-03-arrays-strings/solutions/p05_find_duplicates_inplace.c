/* Problem 05: n integers ka array, har ek 1..n mein; kuch do baar aate hain, baaki ek baar.
 *             O(1) extra space use karke do baar aane wali saari values dhoondho.
 *   [4,3,2,7,8,2,3,1] -> 2 3
 * Approach (index marking): value v index v-1 ki "maalik" hai. Har value v par jao aur
 *   a[v-1] ko negative palto. Agar woh PEHLE SE negative hai, to v pehle dekha gaya tha.
 *   abs() use karo kyunki entry pehle palti ja chuki ho sakti hai.
 *   Aakhir mein signs wapas karo taaki caller ka array na badle.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

int find_duplicates(int *a, int n, int *out)
{
    int k = 0;
    for (int i = 0; i < n; i++) {
        int v = abs(a[i]);
        if (a[v - 1] < 0) out[k++] = v;      /* doosri baar */
        else a[v - 1] = -a[v - 1];           /* dekha hua mark karo */
    }
    for (int i = 0; i < n; i++) a[i] = abs(a[i]);   /* wapas karo */
    return k;
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    int a[] = {4, 3, 2, 7, 8, 2, 3, 1}, out[100];
    int k = find_duplicates(a, 8, out);
    qsort(out, k, sizeof(int), cmp);
    assert(k == 2 && out[0] == 2 && out[1] == 3);
    assert(a[0] == 4 && a[7] == 1);           /* input wapas aa gaya */

    int r[100], cnt[101];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 100);
        for (int v = 1; v <= n; v++) cnt[v] = 0;
        for (int i = 0; i < n; i++) {        /* input banao: har value zyada se zyada do baar */
            int v;
            do v = rnd_range(1, n); while (cnt[v] == 2);
            cnt[v]++; r[i] = v;
        }
        k = find_duplicates(r, n, out);
        int expect = 0;
        for (int v = 1; v <= n; v++) expect += (cnt[v] == 2);
        assert(k == expect);
        for (int i = 0; i < k; i++) assert(cnt[out[i]] == 2);
    }
    printf("p05 OK\n");
    return 0;
}
