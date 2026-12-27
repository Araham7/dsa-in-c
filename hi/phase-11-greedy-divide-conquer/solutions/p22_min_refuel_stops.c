/* प्रश्न 22: न्यूनतम refuelling stops। Car 'fuel' लीटर से शुरू होती है (1 लीटर =
 *             1 km) और उसे 'target' km पहुँचना है। Position pos[i] पर station i में
 *             gas[i] लीटर हैं। सबसे कम stops, या -1।
 * HINDSIGHT के साथ greedy: जितना fuel ले जाए उतना चलाएँ, हर पार किए station को
 * MAX-heap में याद रखते हुए। जब ख़त्म होने वाला हो, मान लें आप उस station पर रुके थे
 * जिसमें पार किए गए stations में सबसे ज़्यादा fuel था (max pop करें)। दोहराएँ।
 * हर stop सबसे अच्छी "extra पहुँच" है, इसलिए pops की संख्या न्यूनतम है।
 * Exact DP से जाँचा: best[k] = ठीक k stops के साथ सबसे दूर पहुँच।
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
        while (i < n && pos[i] <= reach) heap_push(&h, -(long long)gas[i++]);   /* पार किए stations */
        if (!h.n) { heap_free(&h); return -1; }
        reach += -heap_pop(&h);                        /* पार किए सबसे बड़े पर refuel करें */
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
        long long best[20];                            /* best[k] = k stops इस्तेमाल करके max पहुँच */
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
