/* Problem 34: All elements appearing MORE than n/3 times (there can be at most 2).
 * Extended BOYER-MOORE voting with two candidates and two counters:
 *   x equals a candidate -> its counter++
 *   a counter is 0       -> x becomes that candidate
 *   otherwise            -> decrement BOTH counters (x and the two candidates cancel)
 * Then VERIFY both candidates with a counting pass. O(n) time, O(1) memory.
 * Checked against counting with an array. Output sorted ascending.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int majority_n3(const int *a, int n, int *out)
{
    int c1 = 0, c2 = 1, k1 = 0, k2 = 0;                /* c1 != c2 initially */
    for (int i = 0; i < n; i++) {
        if (a[i] == c1) k1++;
        else if (a[i] == c2) k2++;
        else if (!k1) { c1 = a[i]; k1 = 1; }
        else if (!k2) { c2 = a[i]; k2 = 1; }
        else { k1--; k2--; }
    }
    k1 = k2 = 0;
    for (int i = 0; i < n; i++) { k1 += a[i] == c1; k2 += a[i] == c2; }
    int m = 0;
    if (k1 > n / 3) out[m++] = c1;
    if (k2 > n / 3 && c2 != c1) out[m++] = c2;
    if (m == 2 && out[0] > out[1]) { int t = out[0]; out[0] = out[1]; out[1] = t; }
    return m;
}

int main(void)
{
    int a[] = {3, 2, 3}, b[] = {1, 2}, o[2];
    assert(majority_n3(a, 3, o) == 1 && o[0] == 3 && majority_n3(b, 2, o) == 2);
    int x[600];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 600);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 3) ? rnd(0, 2) : rnd(0, 9);
        int cnt[10] = {0}, want[2], w = 0;
        for (int i = 0; i < n; i++) cnt[x[i]]++;
        for (int v = 0; v < 10; v++) if (cnt[v] > n / 3) want[w++] = v;
        int k = majority_n3(x, n, o);
        assert(k == w);
        for (int i = 0; i < k; i++) assert(o[i] == want[i]);
    }
    printf("p34 OK\n");
    return 0;
}
