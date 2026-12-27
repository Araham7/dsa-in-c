/* Problem 22: Minimum refuelling stops. Car 'fuel' litre se shuru hoti hai (1 litre =
 *             1 km) aur use 'target' km pahunchna hai. Position pos[i] par station i mein
 *             gas[i] litre hain. Sabse kam stops, ya -1.
 * HINDSIGHT ke saath greedy: jitna fuel le jaaye utna chalao, har paar kiye station ko
 * MAX-heap mein yaad rakhte hue. Jab khatam hone wala ho, maan lo tum us station par ruke the
 * jismein paar kiye gaye stations mein SABSE ZYADA fuel tha (max pop karo). Dohraao.
 * Har stop sabse achhi "extra pahunch" hai, isliye pops ki sankhya minimal hai.
 * Exact DP se jaancha: best[k] = exact k stops ke saath sabse door pahunch.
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
        while (i < n && pos[i] <= reach) heap_push(&h, -(long long)gas[i++]);   /* paar kiye stations */
        if (!h.n) { heap_free(&h); return -1; }
        reach += -heap_pop(&h);                        /* paar kiye sabse bade par refuel karo */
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
        long long best[20];                            /* best[k] = k stops use karke max pahunch */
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
