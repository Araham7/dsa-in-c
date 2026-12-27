/* Example 02: DP se ginti - climbing stairs.
 *
 * Tum ek baar mein 1 ya 2 seedhiyan chadh sakte ho. Step n tak pahunchne ke tareeke?
 *   ways(n) = ways(n-1) + ways(n-2)   (AAKHRI move 1-step tha ya 2-step)
 * Saamaanya version: allowed step sizes S = {s1, s2, ...}, kuch steps TOOTE:
 *   ways(i) = 0 agar i toota hai, warna S mein s ke liye ways(i - s) ka sum
 * DP RECIPE jo hum har problem ke liye use karenge:
 *   1. STATE      dp[i] ka matlab kya hai?               "step i par khade hone ke tareeke"
 *   2. TRANSITION dp[i] chhote states ko kaise use karta hai?  "aakhri move par sum"
 *   3. BASE CASE  dp[0] = 1 (neeche khade hone ka ek tareeka: kuch mat karo)
 *   4. ORDER      i = 1, 2, ..., n  (har dependency chhoti hai)
 *   5. ANSWER     dp[n]
 * Saare move sequences ke brute-force enumeration se jaancha gaya.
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
        if (broken[i]) continue;                       /* dp[i] 0 rehta hai */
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
