/* Problem 17: Intersection of two arrays WITH multiplicity, in the order of b.
 *   [1,2,2,1] & [2,2] -> [2,2];   [4,9,5] & [9,4,9,8,4] -> [9,4]
 * Count a's values, then for each b[j] with count > 0: output it and decrement.
 * Follow-up: if one array is huge (on disk), build the map from the
 * SMALLER array (it fits in memory) and stream the bigger one past it.
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

int intersect(const int *a, int n, const int *b, int m, int *out)
{
    HMap *c = hm_new(n);
    for (int i = 0; i < n; i++) (*hm_ref(c, a[i], 0))++;
    int k = 0;
    for (int j = 0; j < m; j++) {
        int f = hm_find(c, b[j]);
        if (f >= 0 && c->val[f] > 0) { c->val[f]--; out[k++] = b[j]; }
    }
    hm_free(c);
    return k;
}

int main(void)
{
    int a[] = {4, 9, 5}, b[] = {9, 4, 9, 8, 4}, o[8];
    assert(intersect(a, 3, b, 5, o) == 2 && o[0] == 9 && o[1] == 4);
    int x[300], y[300], r[300];
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 300), m = rnd(0, 300);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 30);
        for (int i = 0; i < m; i++) y[i] = rnd(0, 30);
        char used[300] = {0};                             /* brute: match each b[j] to an unused equal a[i] */
        int want[300], w = 0;
        for (int j = 0; j < m; j++) for (int i = 0; i < n; i++) if (!used[i] && x[i] == y[j]) { used[i] = 1; want[w++] = y[j]; break; }
        int k = intersect(x, n, y, m, r);
        assert(k == w);
        for (int i = 0; i < k; i++) assert(r[i] == want[i]);
    }
    printf("p17 OK\n");
    return 0;
}
