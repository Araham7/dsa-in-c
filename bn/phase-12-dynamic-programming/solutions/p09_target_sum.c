/* সমস্যা 09: Target sum। প্রতিটি সংখ্যার আগে + বা - বসাও; কত উপায়ে
 *             মোট 'target' হয়?   [1,1,1,1,1], 3 -> 5
 * বীজগণিত একে subset গণনায় বদলায়: যদি P = "+" সংখ্যার যোগফল আর S = মোট,
 * তবে P - (S - P) = target  =>  P = (S + target) / 2। যোগফল P-এর subset গোনো
 * (0/1 knapsack COUNT, নিচে loop)। অসম্ভব যদি S + target বিজোড় বা ঋণাত্মক।
 * শূন্য গণনা দ্বিগুণ করে (+0 আর -0 আলাদা চিহ্ন পছন্দ) - DP তা সামলায়।
 * সব 2^n চিহ্ন pattern চেষ্টা করে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

long long target_sum(const int *a, int n, int target)
{
    int S = 0;
    for (int i = 0; i < n; i++) S += a[i];
    if (abs(target) > S || (S + target) % 2) return 0;
    int P = (S + target) / 2;
    long long *dp = calloc(P + 1, sizeof(long long));
    dp[0] = 1;
    for (int i = 0; i < n; i++) for (int s = P; s >= a[i]; s--) dp[s] += dp[s - a[i]];
    long long r = dp[P];
    free(dp);
    return r;
}

int main(void)
{
    int a[] = {1, 1, 1, 1, 1};
    assert(target_sum(a, 5, 3) == 5);
    int x[18];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 15), t = rnd(-20, 20);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 6);
        long long want = 0;
        for (int mask = 0; mask < (1 << n); mask++) { int s = 0; for (int i = 0; i < n; i++) s += (mask >> i & 1) ? x[i] : -x[i]; want += s == t; }
        assert(target_sum(x, n, t) == want);
    }
    printf("p09 OK\n");
    return 0;
}
