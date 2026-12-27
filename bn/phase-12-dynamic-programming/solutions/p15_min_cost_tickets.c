/* সমস্যা 15: Train ticket-এর ন্যূনতম খরচ। তুমি বছরের কিছু দিনে ভ্রমণ করো;
 *             pass-এর খরচ c1 (1 দিন), c7 (টানা 7 দিন), c30 (30 দিন)।
 *             সব ভ্রমণ দিন ঢাকার সবচেয়ে সস্তা উপায়?
 * dp[d] = day d পর্যন্ত সব ভ্রমণ দিন ঢাকার সবচেয়ে সস্তা খরচ
 *   ভ্রমণ দিন নয়: dp[d] = dp[d-1]
 *   ভ্রমণ দিন:       min(dp[d-1] + c1, dp[d-7] + c7, dp[d-30] + c30)   (index < 0 -> 0)
 * Brute force দিয়ে যাচাই: প্রথম না-ঢাকা দিনে recursively একটি pass বাছো।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int min_cost(const int *days, int n, int c1, int c7, int c30)   /* days sorted, 1..365-এ */
{
    int dp[366] = {0};
    char travel[366] = {0};
    for (int i = 0; i < n; i++) travel[days[i]] = 1;
    for (int d = 1; d <= 365; d++) {
        if (!travel[d]) { dp[d] = dp[d - 1]; continue; }
        int a = dp[d - 1] + c1, b = dp[d >= 7 ? d - 7 : 0] + c7, c = dp[d >= 30 ? d - 30 : 0] + c30;
        dp[d] = a < b ? (a < c ? a : c) : (b < c ? b : c);
    }
    return dp[365];
}

static int brute(const int *days, int n, int i, int c1, int c7, int c30)
{
    if (i == n) return 0;
    int best = 1 << 30, len[3] = {1, 7, 30}, cost[3] = {c1, c7, c30};
    for (int k = 0; k < 3; k++) {
        int j = i;
        while (j < n && days[j] < days[i] + len[k]) j++;   /* days[i]-এ কেনা pass এগুলো ঢাকে */
        int r = cost[k] + brute(days, n, j, c1, c7, c30);
        if (r < best) best = r;
    }
    return best;
}

int main(void)
{
    int a[] = {1, 4, 6, 7, 8, 20}, b[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 30, 31};
    assert(min_cost(a, 6, 2, 7, 15) == 11 && min_cost(b, 12, 2, 7, 15) == 17);
    int d[20];
    for (int it = 0; it < 2000; it++) {
        int n = 0, day = 0;
        for (int k = rnd(0, 14); k > 0 && day < 365; k--) { day += rnd(1, 20); if (day <= 365) d[n++] = day; }
        int c1 = rnd(1, 5), c7 = rnd(3, 25), c30 = rnd(10, 90);
        assert(min_cost(d, n, c1, c7, c30) == brute(d, n, 0, c1, c7, c30));
    }
    printf("p15 OK\n");
    return 0;
}
