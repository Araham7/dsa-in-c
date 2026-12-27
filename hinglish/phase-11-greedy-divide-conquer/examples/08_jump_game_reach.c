/* Example 08: "Sabse door pahunch" greedy - jump game I aur II.
 *   a[i] = index i se maximum jump lambai.
 *   I : kya tum aakhri index tak pahunch sakte ho?   i <= reach par reach = max(i + a[i]) rakho
 *   II: aakhri index tak sabse kam jumps? Bina queue ke LEVELS se BFS: k jumps se
 *       pahunchne laayak saare indices ek window [l, r] banate hain; agli window uske andar se
 *       sabse door pahunch par khatam hoti hai.  O(n).
 * Asli zindagi: patthron par koodta mendhak; petrol pumps chunta truck (har pump
 * tumhe a[i] km aur chalaane deta hai).
 * O(n^2) DP se jaancha gaya.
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

int min_jumps(const int *a, int n)                     /* asambhav ho to -1 */
{
    int jumps = 0, l = 0, r = 0;                       /* current window = 'jumps' jumps mein pahunchne laayak indices */
    while (r < n - 1) {
        int far = r;
        for (int i = l; i <= r; i++) if (i + a[i] > far) far = i + a[i];
        if (far == r) return -1;                       /* atak gaye */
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
