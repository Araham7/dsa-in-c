/* Problem 25: n/3 se ZYADA baar aane wale saare elements (zyada se zyada 2 hote hain).
 *   [3,2,3] -> 3,   [1,2] -> 1 2,   [1,1,1,3,3,2,2,2] -> 1 2
 * DO candidates ke saath Extended Boyer-Moore:
 *   x == c1 -> n1++;  x == c2 -> n2++;
 *   n1 == 0 -> c1 = x, n1 = 1;  n2 == 0 -> c2 = x, n2 = 1;
 *   warna n1--, n2--   (x har ek mein se ek cancel karta hai)
 * Phir doosre pass se dono candidates verify karo. O(n), O(1).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

int majority_n3(const int *a, int n, int *out)
{
    int c1 = 0, c2 = 1, n1 = 0, n2 = 0;          /* shuru mein c1 != c2 */
    for (int i = 0; i < n; i++) {
        int x = a[i];
        if (x == c1) n1++;
        else if (x == c2) n2++;
        else if (n1 == 0) { c1 = x; n1 = 1; }
        else if (n2 == 0) { c2 = x; n2 = 1; }
        else { n1--; n2--; }
    }
    int f1 = 0, f2 = 0, k = 0;
    for (int i = 0; i < n; i++) { f1 += (a[i] == c1); f2 += (a[i] == c2); }
    if (f1 * 3 > n) out[k++] = c1;
    if (f2 * 3 > n && c2 != c1) out[k++] = c2;
    if (k == 2 && out[0] > out[1]) { int t = out[0]; out[0] = out[1]; out[1] = t; }
    return k;
}

int main(void)
{
    int o[2];
    int a[] = {3, 2, 3};
    assert(majority_n3(a, 3, o) == 1 && o[0] == 3);
    int b[] = {1, 1, 1, 3, 3, 2, 2, 2};
    assert(majority_n3(b, 8, o) == 2 && o[0] == 1 && o[1] == 2);
    int r[100], cnt[6];
    for (int t = 0; t < 2000; t++) {
        int n = rnd_range(1, 100), want[2], w = 0;
        for (int v = 0; v < 6; v++) cnt[v] = 0;
        for (int i = 0; i < n; i++) { r[i] = rnd_range(0, 3) == 0 ? rnd_range(0, 5) : rnd_range(0, 1); cnt[r[i]]++; }
        for (int v = 0; v < 6; v++) if (cnt[v] * 3 > n) want[w++] = v;
        int k = majority_n3(r, n, o);
        assert(k == w);
        for (int i = 0; i < k; i++) assert(o[i] == want[i]);
    }
    printf("p25 OK\n");
    return 0;
}
