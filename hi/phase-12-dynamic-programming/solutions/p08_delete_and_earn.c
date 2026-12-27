/* प्रश्न 08: Delete and earn। ऐरे से एक संख्या x चुनें: x कमाएँ, और x-1 और x+1 की
 *             हर copy delete हो जाती है। दोहराएँ। अधिकतम total?
 *   [3, 4, 2] -> 6;   [2, 2, 3, 3, 3, 4] -> 9
 * x एक बार लेना मतलब सभी copies लेना (वे x ख़ुद से कभी delete नहीं होतीं), इसलिए
 * earn[x] = x * count(x)। x चुनना x-1 और x+1 को मना करता है: यह value line 0, 1, 2, ..., max
 * पर HOUSE ROBBER है।
 * अलग मानों के subsets पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long delete_and_earn(const int *a, int n)
{
    long long earn[10001] = {0};
    int mx = 0;
    for (int i = 0; i < n; i++) { earn[a[i]] += a[i]; if (a[i] > mx) mx = a[i]; }
    long long p2 = 0, p1 = 0;
    for (int v = 0; v <= mx; v++) { long long cur = p1 > p2 + earn[v] ? p1 : p2 + earn[v]; p2 = p1; p1 = cur; }
    return p1;
}

int main(void)
{
    int a[] = {3, 4, 2}, b[] = {2, 2, 3, 3, 3, 4};
    assert(delete_and_earn(a, 3) == 6 && delete_and_earn(b, 6) == 9);
    int x[40];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 30);
        for (int i = 0; i < n; i++) x[i] = rnd(1, 12);
        long long best = 0;
        for (int mask = 0; mask < (1 << 13); mask++) {   /* कौन से अलग मान लिए गए */
            if (mask & (mask >> 1)) continue;
            long long s = 0;
            for (int i = 0; i < n; i++) if (mask >> x[i] & 1) s += x[i];
            if (s > best) best = s;
        }
        assert(delete_and_earn(x, n) == best);
    }
    printf("p08 OK\n");
    return 0;
}
