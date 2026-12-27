/* Problem 03: Gas station circuit. Station i par gas[i] litre, station i+1 tak chalaane ke liye
 *             cost[i] litre (circular). Woh start station dhoondho jahan se tum
 *             poora chakkar ek baar chala sako, ya -1. (Jawab maujood ho to unique hai.)
 * Greedy, ek pass:
 *   - agar kul gas < kul cost: asambhav
 *   - 'start' se chalao; agar tank station i par negative ho jaaye, start aur i ke
 *     beech ka KOI station bhi jawab nahi ho sakta (har ek i par aur bhi kam
 *     fuel ke saath pahunchta), isliye i+1 se dobara shuru karo.
 * Har start ko simulate karke jaancha gaya.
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
        if (tank < 0) { start = i + 1; tank = 0; }      /* start..i saare chhodo */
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
