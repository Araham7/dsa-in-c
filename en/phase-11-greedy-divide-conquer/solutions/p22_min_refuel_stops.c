/* Problem 22: Minimum refuelling stops. A car starts with 'fuel' litres (1 litre =
 *             1 km) and must reach 'target' km. Station i at position pos[i] has
 *             gas[i] litres. Fewest stops, or -1.
 * Greedy with HINDSIGHT: drive as far as the fuel allows, remembering every station
 * passed in a MAX-heap. When you'd run out, pretend you had stopped at the station
 * with the MOST fuel among those passed (pop the max). Repeat.
 * Each stop is the best possible "extra reach", so the number of pops is minimal.
 * Checked against an exact DP: best[k] = farthest reach with exactly k stops.
 */
#include <stdio.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

int min_stops(long long target, long long fuel, const int *pos, const int *gas, int n)   /* pos sorted */
{
    Heap h = {0};
    int stops = 0, i = 0;
    long long reach = fuel;
    while (reach < target) {
        while (i < n && pos[i] <= reach) heap_push(&h, -(long long)gas[i++]);   /* passed stations */
        if (!h.n) { heap_free(&h); return -1; }
        reach += -heap_pop(&h);                        /* refuel at the biggest one we passed */
        stops++;
    }
    heap_free(&h);
    return stops;
}

int main(void)
{
    int p[] = {10, 20, 30, 60}, g[] = {60, 30, 30, 40};
    assert(min_stops(100, 10, p, g, 4) == 2);
    int pos[20], gas[20];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 15);
        long long target = rnd(1, 200), fuel = rnd(1, 60);
        int x = 0;
        for (int i = 0; i < n; i++) { x += rnd(1, 15); pos[i] = x; gas[i] = rnd(1, 40); }
        long long best[20];                            /* best[k] = max reach using k stops */
        for (int k = 0; k <= n; k++) best[k] = -1;
        best[0] = fuel;
        for (int i = 0; i < n; i++) for (int k = i; k >= 0; k--) if (best[k] >= pos[i] && best[k] + gas[i] > best[k + 1]) best[k + 1] = best[k] + gas[i];
        int want = -1;
        for (int k = 0; k <= n && want < 0; k++) if (best[k] >= target) want = k;
        assert(min_stops(target, fuel, pos, gas, n) == want);
    }
    printf("p22 OK\n");
    return 0;
}
