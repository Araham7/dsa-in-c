/* উদাহরণ 08: "সবচেয়ে দূরে পৌঁছানো" greedy - jump game I আর II।
 *   a[i] = index i থেকে সর্বোচ্চ jump দৈর্ঘ্য।
 *   I : শেষ index-এ পৌঁছানো যাবে?   i <= reach-এ reach = max(i + a[i]) রাখো
 *   II: শেষ index-এ সবচেয়ে কম jump? queue ছাড়া LEVEL ধরে BFS: k-টি jump-এ
 *       পৌঁছনীয় সব index একটি window [l, r] বানায়; পরের window তার ভেতর থেকে
 *       সবচেয়ে দূরের পৌঁছানোয় শেষ হয়।  O(n)।
 * বাস্তব জীবন: পাথরে লাফানো ব্যাঙ; petrol pump বাছা truck (প্রতিটি pump
 * তোমাকে আরও a[i] km চালাতে দেয়)।
 * O(n^2) DP দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int can_reach(const int *a, int n)
{
    int reach = 0;
    for (int i = 0; i < n && i <= reach; i++) if (i + a[i] > reach) reach = i + a[i];
    return reach >= n - 1;
}

int min_jumps(const int *a, int n)                     /* অসম্ভব হলে -1 */
{
    int jumps = 0, l = 0, r = 0;                       /* বর্তমান window = 'jumps'-টি jump-এ পৌঁছনীয় index */
    while (r < n - 1) {
        int far = r;
        for (int i = l; i <= r; i++) if (i + a[i] > far) far = i + a[i];
        if (far == r) return -1;                       /* আটকে গেছে */
        l = r + 1; r = far; jumps++;
    }
    return jumps;
}

int main(void)
{
    int a[] = {2, 3, 1, 1, 4}, b[] = {3, 2, 1, 0, 4};
    assert(can_reach(a, 5) && !can_reach(b, 5) && min_jumps(a, 5) == 2 && min_jumps(b, 5) == -1);
    int x[300], dp[300];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 300);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 4);
        for (int i = 0; i < n; i++) dp[i] = -1;
        dp[0] = 0;
        for (int i = 0; i < n; i++) if (dp[i] >= 0) for (int j = i + 1; j <= i + x[i] && j < n; j++) if (dp[j] < 0 || dp[i] + 1 < dp[j]) dp[j] = dp[i] + 1;
        assert(can_reach(x, n) == (dp[n - 1] >= 0) && min_jumps(x, n) == dp[n - 1]);
    }
    printf("jump game OK\n");
    return 0;
}
