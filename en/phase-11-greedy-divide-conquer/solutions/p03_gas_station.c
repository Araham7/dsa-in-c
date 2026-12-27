/* Problem 03: Gas station circuit. gas[i] litres at station i, cost[i] litres to
 *             drive to station i+1 (circular). Find the start station from which you
 *             can drive the whole circle once, or -1. (The answer is unique if it exists.)
 * Greedy, one pass:
 *   - if total gas < total cost: impossible
 *   - drive from 'start'; if the tank goes negative at station i, NO station
 *     between start and i can be the answer either (each would arrive at i with
 *     even less fuel), so restart from i+1.
 * Checked against simulating every start.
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
        if (tank < 0) { start = i + 1; tank = 0; }      /* skip all of start..i */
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
