/* সমস্যা 22: ন্যূনতম refuelling stop। গাড়ি 'fuel' লিটার নিয়ে শুরু (1 লিটার =
 *             1 km) আর 'target' km পৌঁছাতে হবে। অবস্থান pos[i]-এ station i-তে
 *             gas[i] লিটার। সবচেয়ে কম stop, বা -1।
 * HINDSIGHT-সহ greedy: fuel যতদূর নেয় চালাও, পেরোনো প্রতিটি station
 * MAX-heap-এ মনে রেখে। ফুরিয়ে আসলে ধরো তুমি সেই station-এ থেমেছিলে
 * যেখানে পেরোনো station-গুলোর মধ্যে সবচেয়ে বেশি fuel ছিল (max pop করো)। পুনরাবৃত্তি করো।
 * প্রতিটি stop সেরা "বাড়তি পৌঁছানো", তাই pop-এর সংখ্যা ন্যূনতম।
 * নির্ভুল DP দিয়ে যাচাই: best[k] = ঠিক k-টি stop-এ সবচেয়ে দূরে পৌঁছানো।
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
        while (i < n && pos[i] <= reach) heap_push(&h, -(long long)gas[i++]);   /* পেরোনো station */
        if (!h.n) { heap_free(&h); return -1; }
        reach += -heap_pop(&h);                        /* পেরোনো সবচেয়ে বড়টিতে refuel করো */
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
        long long best[20];                            /* best[k] = k-টি stop ব্যবহার করে সর্বোচ্চ পৌঁছানো */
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
