/* উদাহরণ 02: DP দিয়ে গণনা - climbing stairs।
 *
 * তুমি একবারে 1 বা 2 সিঁড়ি উঠতে পারো। Step n-এ পৌঁছানোর উপায়?
 *   ways(n) = ways(n-1) + ways(n-2)   (শেষ move 1-step বা 2-step ছিল)
 * সাধারণ সংস্করণ: অনুমোদিত step size S = {s1, s2, ...}, কিছু step ভাঙা:
 *   ways(i) = 0 যদি i ভাঙা, নইলে S-এর s-এর জন্য ways(i - s)-এর যোগফল
 * DP RECIPE যা আমরা প্রতিটি সমস্যায় ব্যবহার করব:
 *   1. STATE      dp[i]-এর মানে কী?               "step i-তে দাঁড়ানোর উপায়"
 *   2. TRANSITION dp[i] ছোট state কীভাবে ব্যবহার করে?  "শেষ move-এর ওপর যোগফল"
 *   3. BASE CASE  dp[0] = 1 (নিচে দাঁড়ানোর একটি উপায়: কিছু না করা)
 *   4. ORDER      i = 1, 2, ..., n  (প্রতিটি dependency ছোট)
 *   5. ANSWER     dp[n]
 * সব move sequence-এর brute-force গণনা দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MOD 1000000007LL

long long ways(int n, const int *steps, int k, const char *broken)
{
    long long dp[200] = {0};
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        if (broken[i]) continue;                       /* dp[i] 0 থাকে */
        for (int j = 0; j < k; j++) if (i - steps[j] >= 0) dp[i] = (dp[i] + dp[i - steps[j]]) % MOD;
    }
    return dp[n];
}

static long long brute(int at, int n, const int *steps, int k, const char *broken)
{
    if (at == n) return 1;
    long long c = 0;
    for (int j = 0; j < k; j++) { int nx = at + steps[j]; if (nx <= n && !broken[nx]) c += brute(nx, n, steps, k, broken); }
    return c;
}

int main(void)
{
    int s12[] = {1, 2};
    char none[200] = {0};
    printf("stairs with 1 or 2 steps: n=10 -> %lld ways, n=45 -> %lld ways (mod 1e9+7)\n", ways(10, s12, 2, none), ways(45, s12, 2, none));
    assert(ways(10, s12, 2, none) == 89);
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 18), k = rnd(1, 3), st[3];
        for (int j = 0; j < k; j++) st[j] = rnd(1, 4);
        char br[200] = {0};
        for (int i = 1; i < n; i++) br[i] = rnd(0, 6) == 0;
        assert(ways(n, st, k, br) == brute(0, n, st, k, br));
    }
    printf("counting DP OK\n");
    return 0;
}
