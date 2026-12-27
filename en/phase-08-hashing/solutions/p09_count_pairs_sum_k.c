/* Problem 09: COUNT the pairs i < j with a[i] + a[j] == k (values may repeat).
 *   [1,5,7,-1,5], k=6 -> 3   ((1,5), (7,-1), (1,5))
 * One pass: before inserting a[j], add count[k - a[j]] to the answer.
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

long long count_pairs(const int *a, int n, long long k)
{
    HMap *m = hm_new(n);
    long long ans = 0;
    for (int j = 0; j < n; j++) {
        ans += hm_get_or(m, k - a[j], 0);              /* all earlier partners */
        (*hm_ref(m, a[j], 0))++;
    }
    hm_free(m);
    return ans;
}

int main(void)
{
    int a[] = {1, 5, 7, -1, 5};
    assert(count_pairs(a, 5, 6) == 3);
    int b[] = {1, 1, 1, 1};
    assert(count_pairs(b, 4, 2) == 6);
    int c[1500];
    for (int t = 0; t < 200; t++) {
        int n = rnd(0, 1500), k = rnd(-20, 20);
        for (int i = 0; i < n; i++) c[i] = rnd(-15, 15);
        long long want = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) want += c[i] + c[j] == k;
        assert(count_pairs(c, n, k) == want);
    }
    printf("p09 OK\n");
    return 0;
}
