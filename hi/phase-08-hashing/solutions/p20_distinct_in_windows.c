/* प्रश्न 20: आकार k की हर window में DISTINCT मानों की संख्या।
 *   [1,2,1,3,4,2,3], k=4 -> [3,4,4,3]
 * Map मान -> window के अंदर गिनती; 'distinct' सिर्फ़ तब बदलता है जब गिनती
 * 0->1 (नया मान) या 1->0 (मान window से गया) हो। O(n)।
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

void distinct_windows(const int *a, int n, int k, int *out)
{
    HMap *m = hm_new(k + 1);
    int distinct = 0;
    for (int i = 0; i < n; i++) {
        if ((*hm_ref(m, a[i], 0))++ == 0) distinct++;
        if (i >= k) {
            long long *c = hm_ref(m, a[i - k], 0);
            if (--*c == 0) { distinct--; hm_del(m, a[i - k]); }   /* delete करें ताकि map छोटा रहे */
        }
        if (i >= k - 1) out[i - k + 1] = distinct;
    }
    hm_free(m);
}

int main(void)
{
    int a[] = {1, 2, 1, 3, 4, 2, 3}, o[4], e[] = {3, 4, 4, 3};
    distinct_windows(a, 7, 4, o);
    for (int i = 0; i < 4; i++) assert(o[i] == e[i]);
    int b[1000], r[1000];
    for (int t = 0; t < 200; t++) {
        int n = rnd(1, 1000), k = rnd(1, n);
        for (int i = 0; i < n; i++) b[i] = rnd(0, 25);
        distinct_windows(b, n, k, r);
        for (int s = 0; s + k <= n; s++) {
            int seen[26] = {0}, d = 0;
            for (int j = s; j < s + k; j++) if (!seen[b[j]]++) d++;
            assert(r[s] == d);
        }
    }
    printf("p20 OK\n");
    return 0;
}
