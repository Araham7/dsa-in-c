/* সমস্যা 24: CIRCULAR অ্যারেতে সর্বোচ্চ subarray যোগফল (শেষ শুরুর সাথে জোড়া;
 *             প্রতিটি উপাদান সর্বোচ্চ একবার)।
 *   [5,-3,5] -> 10 (5 + 5 wrapping),  [-3,-2,-3] -> -2
 * উত্তর = max(সাধারণ Kadane, total - ন্যূনতম subarray)
 *   (wrap-around subarray = মাঝের একটি টুকরো বাদে সব; ক্ষুদ্রতম
 *    টুকরো বাদ দাও)। সব সংখ্যা ঋণাত্মক হলে total - min = 0 মানে "কিছুই
 *    নিও না", যা চলবে না -> সাধারণ Kadane ফেরত দাও।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long max_circular(const int *a, int n)
{
    long long total = 0, cur_max = 0, best = a[0], cur_min = 0, worst = a[0];
    for (int i = 0; i < n; i++) {
        total += a[i];
        cur_max = (cur_max > 0 ? cur_max : 0) + a[i];
        if (cur_max > best) best = cur_max;
        cur_min = (cur_min < 0 ? cur_min : 0) + a[i];
        if (cur_min < worst) worst = cur_min;
    }
    if (best < 0) return best;
    return best > total - worst ? best : total - worst;
}

int main(void)
{
    int a[] = {5, -3, 5}, b[] = {-3, -2, -3}, c[] = {1, -2, 3, -2};
    assert(max_circular(a, 3) == 10 && max_circular(b, 3) == -2 && max_circular(c, 4) == 3);
    int r[60];
    for (int t = 0; t < 1000; t++) {
        int n = rnd_range(1, 60);
        for (int i = 0; i < n; i++) r[i] = rnd_range(-20, 20);
        long long best = r[0];
        for (int s = 0; s < n; s++) {              /* প্রতিটি শুরু, প্রতিটি দৈর্ঘ্য 1..n */
            long long sum = 0;
            for (int len = 1; len <= n; len++) { sum += r[(s + len - 1) % n]; if (sum > best) best = sum; }
        }
        assert(max_circular(r, n) == best);
    }
    printf("p24 OK\n");
    return 0;
}
