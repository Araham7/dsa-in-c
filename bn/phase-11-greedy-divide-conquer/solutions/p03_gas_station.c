/* সমস্যা 03: Gas station circuit। Station i-তে gas[i] লিটার, station i+1-এ যেতে
 *             cost[i] লিটার (circular)। সেই start station খোঁজো যেখান থেকে
 *             পুরো বৃত্ত একবার চালাতে পারো, বা -1। (উত্তর থাকলে অনন্য।)
 * Greedy, এক pass:
 *   - মোট gas < মোট cost হলে: অসম্ভব
 *   - 'start' থেকে চালাও; station i-তে tank ঋণাত্মক হলে start আর i-এর
 *     মধ্যের কোনো station-ও উত্তর হতে পারে না (প্রত্যেকে i-তে আরও কম
 *     fuel নিয়ে পৌঁছাত), তাই i+1 থেকে আবার শুরু করো।
 * প্রতিটি start simulate করে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int can_complete(const int *gas, const int *cost, int n)
{
    long long total = 0, tank = 0;
    int start = 0;
    for (int i = 0; i < n; i++) {
        total += gas[i] - cost[i];
        tank += gas[i] - cost[i];
        if (tank < 0) { start = i + 1; tank = 0; }      /* start..i সব বাদ দাও */
    }
    return total >= 0 ? start : -1;
}

int main(void)
{
    int g[] = {1, 2, 3, 4, 5}, c[] = {3, 4, 5, 1, 2};
    assert(can_complete(g, c, 5) == 3);
    int x[50], y[50];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 40);
        for (int i = 0; i < n; i++) { x[i] = rnd(0, 10); y[i] = rnd(0, 10); }
        int want = -1;
        for (int s = 0; s < n && want < 0; s++) {
            long long tank = 0; int ok = 1;
            for (int k = 0; k < n && ok; k++) { int i = (s + k) % n; tank += x[i] - y[i]; if (tank < 0) ok = 0; }
            if (ok) want = s;
        }
        assert(can_complete(x, y, n) == want);
    }
    printf("p03 OK\n");
    return 0;
}
