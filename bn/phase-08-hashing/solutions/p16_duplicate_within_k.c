/* সমস্যা 16: এমন i != j কি আছে যেখানে a[i] == a[j] আর |i - j| <= k?
 *   [1,2,3,1], k=3 -> হ্যাঁ;  [1,2,3,1,2,3], k=2 -> না
 * পদ্ধতি 1: map মান -> শেষ দেখা index।
 * পদ্ধতি 2: শেষ k-টি মানের sliding window SET (a[i] insert, a[i-k] delete)।
 * দুটোই brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

int near_dup_last_index(const int *a, int n, int k)
{
    HMap *m = hm_new(n);
    int ans = 0;
    for (int i = 0; i < n && !ans; i++) {
        long long j;
        if (hm_get(m, a[i], &j) && i - j <= k) ans = 1;
        hm_put(m, a[i], i);
    }
    hm_free(m);
    return ans;
}

int near_dup_window(const int *a, int n, int k)
{
    HMap *s = hm_new(k + 1);
    int ans = 0;
    for (int i = 0; i < n && !ans; i++) {
        if (hm_has(s, a[i])) ans = 1;
        hm_put(s, a[i], 1);
        if (i - k >= 0) hm_del(s, a[i - k]);            /* শুধু শেষ k-টি মান রাখো */
    }
    hm_free(s);
    return ans;
}

int main(void)
{
    int a[] = {1, 2, 3, 1}, b[] = {1, 2, 3, 1, 2, 3};
    assert(near_dup_last_index(a, 4, 3) && !near_dup_last_index(b, 6, 2));
    assert(near_dup_window(a, 4, 3) && !near_dup_window(b, 6, 2));
    int c[800];
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 800), k = rnd(0, 30);
        for (int i = 0; i < n; i++) c[i] = rnd(0, 200);
        int want = 0;
        for (int i = 0; i < n && !want; i++) for (int j = i + 1; j <= i + k && j < n; j++) if (c[i] == c[j]) { want = 1; break; }
        assert(near_dup_last_index(c, n, k) == want && near_dup_window(c, n, k) == want);
    }
    printf("p16 OK\n");
    return 0;
}
