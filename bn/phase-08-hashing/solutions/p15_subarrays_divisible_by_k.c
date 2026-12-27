/* সমস্যা 15: যেসব subarray-এর যোগফল k দিয়ে বিভাজ্য তা গোনো।
 *   [4,5,0,-2,-3,1], k=5 -> 7
 * sum(l..r) % k == 0  <=>  P[r+1] % k == P[l] % k।  সমান ভাগশেষ গোনো।
 * ঋণাত্মক সংখ্যায় C-এর % ঋণাত্মক হতে পারে: ((P % k) + k) % k ব্যবহার করো।
 * ভাগশেষ 0..k-1, তাই আকার k-এর অ্যারেই map।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

long long div_by_k(const int *a, int n, int k)
{
    long long *cnt = calloc(k, sizeof(long long)), ans = 0, P = 0;
    cnt[0] = 1;
    for (int i = 0; i < n; i++) {
        P += a[i];
        int r = (int)(((P % k) + k) % k);               /* সবসময় 0..k-1 */
        ans += cnt[r]++;
    }
    free(cnt);
    return ans;
}

int main(void)
{
    int a[] = {4, 5, 0, -2, -3, 1};
    assert(div_by_k(a, 6, 5) == 7);
    int b[] = {-1, 2, 9};
    assert(div_by_k(b, 3, 2) == 2);
    int c[500];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 500), k = rnd(1, 12);
        for (int i = 0; i < n; i++) c[i] = rnd(-30, 30);
        long long want = 0;
        for (int l = 0; l < n; l++) { long long s = 0; for (int r = l; r < n; r++) { s += c[r]; want += s % k == 0; } }
        assert(div_by_k(c, n, k) == want);
    }
    printf("p15 OK\n");
    return 0;
}
