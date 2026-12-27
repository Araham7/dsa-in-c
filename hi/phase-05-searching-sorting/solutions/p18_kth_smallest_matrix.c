/* प्रश्न 18: n x n मैट्रिक्स में k-वाँ सबसे छोटा तत्व जिसकी पंक्तियाँ और स्तंभ
 *             sorted हैं।  [[1,5,9],[10,11,13],[12,13,15]], k = 8 -> 13
 * [min, max] में मान v पर binary search:
 *   count(v) = <= v तत्वों की संख्या, staircase walk से O(n) में
 *   (नीचे-बाएँ से शुरू: अगर m[r][c] <= v, ऊपर का पूरा स्तंभ गिनता है -> दाएँ जाएँ)
 * उत्तर सबसे छोटा v है जिसमें count(v) >= k। O(n log(range))।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long count_leq(int n, int m[n][n], int v)
{
    long long cnt = 0;
    int r = n - 1, c = 0;
    while (r >= 0 && c < n) {
        if (m[r][c] <= v) { cnt += r + 1; c++; }   /* स्तंभ c की पंक्तियाँ 0..r सब <= v हैं */
        else r--;
    }
    return cnt;
}

int kth_smallest(int n, int m[n][n], long long k)
{
    int lo = m[0][0], hi = m[n - 1][n - 1];
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (count_leq(n, m, mid) >= k) hi = mid; else lo = mid + 1;
    }
    return lo;
}

int main(void)
{
    int a[3][3] = { {1, 5, 9}, {10, 11, 13}, {12, 13, 15} };
    assert(kth_smallest(3, a, 8) == 13);
    for (int t = 0; t < 200; t++) {
        int n = sc_rand(1, 12);
        int g[n][n], flat[144];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            int up = i ? g[i - 1][j] : -20, left = j ? g[i][j - 1] : -20;
            g[i][j] = (up > left ? up : left) + sc_rand(0, 3);
            flat[i * n + j] = g[i][j];
        }
        qsort(flat, n * n, sizeof(int), sc_cmp);
        for (int k = 1; k <= n * n; k++) assert(kth_smallest(n, g, k) == flat[k - 1]);
    }
    printf("p18 OK\n");
    return 0;
}
