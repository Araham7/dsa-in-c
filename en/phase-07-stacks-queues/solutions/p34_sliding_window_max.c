/* Problem 34: Sliding window maximum. For every window of size k, its maximum.
 *   [1,3,-1,-3,5,3,6,7], k=3 -> [3,3,5,5,6,7]
 * Deque of INDICES with values decreasing front->back:
 *   - pop from the back while the new value >= back value (they can never be max again)
 *   - pop from the front if it slid out of the window
 *   - front is the window maximum.        O(n) total vs O(n*k) brute force.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

void window_max(const int *a, int n, int k, int *out)
{
    int dq[5000], h = 0, t = 0;                       /* plain array works: each index pushed once */
    for (int i = 0; i < n; i++) {
        while (t > h && a[dq[t - 1]] <= a[i]) t--;
        dq[t++] = i;
        if (dq[h] <= i - k) h++;
        if (i >= k - 1) out[i - k + 1] = a[dq[h]];
    }
}

int main(void)
{
    int a[] = {1, 3, -1, -3, 5, 3, 6, 7}, o[6], e[] = {3, 3, 5, 5, 6, 7};
    window_max(a, 8, 3, o);
    for (int i = 0; i < 6; i++) assert(o[i] == e[i]);
    int b[5000], r[5000];
    for (int t = 0; t < 100; t++) {
        int n = rnd(1, 2000), k = rnd(1, n);
        for (int i = 0; i < n; i++) b[i] = rnd(-100, 100);
        window_max(b, n, k, r);
        for (int s = 0; s + k <= n; s++) { int m = b[s]; for (int j = s; j < s + k; j++) if (b[j] > m) m = b[j]; assert(r[s] == m); }
    }
    printf("p34 OK\n");
    return 0;
}
