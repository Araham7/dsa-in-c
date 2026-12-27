/* Problem 09: Target sum. Har number ke aage + ya - lagao; kitne tareeke
 *             total 'target' dete hain?   [1,1,1,1,1], 3 -> 5
 * Algebra ise subset counting mein badal deta hai: agar P = "+" numbers ka sum aur S = total,
 * to P - (S - P) = target  =>  P = (S + target) / 2. Sum P wale subsets gino
 * (0/1 knapsack COUNT, neeche loop). Asambhav agar S + target odd ya negative hai.
 * Zeros ginti dugni karte hain (+0 aur -0 alag sign choices hain) - DP ise sambhaal leta hai.
 * Saare 2^n sign patterns try karke jaancha gaya.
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
