/* उदाहरण 08: "सबसे दूर पहुँच" greedy - jump game I और II।
 *   a[i] = index i से अधिकतम jump लंबाई।
 *   I : क्या आप आख़िरी index तक पहुँच सकते हैं?   i <= reach पर reach = max(i + a[i]) रखें
 *   II: आख़िरी index तक सबसे कम jumps? बिना queue के LEVELS से BFS: k jumps से
 *       पहुँचने लायक सभी indices एक window [l, r] बनाते हैं; अगली window उसके अंदर से
 *       सबसे दूर पहुँच पर ख़त्म होती है।  O(n)।
 * असल ज़िंदगी: पत्थरों पर कूदता मेंढक; petrol pumps चुनता truck (हर pump
 * आपको a[i] km और चलाने देता है)।
 * O(n^2) DP से जाँचा गया।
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

int min_jumps(const int *a, int n)                     /* असंभव हो तो -1 */
{
    int jumps = 0, l = 0, r = 0;                       /* current window = 'jumps' jumps में पहुँचने लायक indices */
    while (r < n - 1) {
        int far = r;
        for (int i = l; i <= r; i++) if (i + a[i] > far) far = i + a[i];
        if (far == r) return -1;                       /* अटक गए */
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
