/* সমস্যা 12: Ones and zeroes। Binary string; মোট সর্বোচ্চ
 *             m-টি শূন্য আর n-টি এক ব্যবহার করে যত বেশি সম্ভব বাছো।   ["10","0001","111001","1","0"], m=5, n=3 -> 4
 * দুটি capacity-র 0/1 knapsack: dp[z][o] = <= z শূন্য, <= o এক ব্যবহার করে সর্বোচ্চ string।
 * প্রতিটি string-এর জন্য দুটো capacity-ই নিচে loop করো।  O(len * m * n)।
 * Subset-এ brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int find_max_form(char (*s)[12], int k, int m, int n)
{
    int dp[101][101] = {{0}};
    for (int i = 0; i < k; i++) {
        int z = 0, o = 0;
        for (const char *p = s[i]; *p; p++) { if (*p == '0') z++; else o++; }
        for (int a = m; a >= z; a--) for (int b = n; b >= o; b--)
            if (dp[a - z][b - o] + 1 > dp[a][b]) dp[a][b] = dp[a - z][b - o] + 1;
    }
    return dp[m][n];
}

int main(void)
{
    char s1[][12] = {"10", "0001", "111001", "1", "0"};
    assert(find_max_form(s1, 5, 5, 3) == 4);
    char s[14][12];
    for (int it = 0; it < 2000; it++) {
        int k = rnd(0, 12), m = rnd(0, 10), n = rnd(0, 10);
        int z[14], o[14];
        for (int i = 0; i < k; i++) { int L = rnd(1, 5); z[i] = o[i] = 0; for (int j = 0; j < L; j++) { s[i][j] = rnd(0, 1) ? '1' : '0'; if (s[i][j] == '0') z[i]++; else o[i]++; } s[i][L] = '\0'; }
        int best = 0;
        for (int mask = 0; mask < (1 << k); mask++) {
            int tz = 0, to = 0;
            for (int i = 0; i < k; i++) if (mask >> i & 1) { tz += z[i]; to += o[i]; }
            if (tz <= m && to <= n && __builtin_popcount(mask) > best) best = __builtin_popcount(mask);
        }
        assert(find_max_form(s, k, m, n) == best);
    }
    printf("p12 OK\n");
    return 0;
}
