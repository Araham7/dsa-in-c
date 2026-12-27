/* সমস্যা 08: Delete and earn। অ্যারে থেকে একটি সংখ্যা x বাছো: x আয় করো, আর x-1 আর x+1-এর
 *             প্রতিটি copy মুছে যায়। পুনরাবৃত্তি করো। সর্বোচ্চ মোট?
 *   [3, 4, 2] -> 6;   [2, 2, 3, 3, 3, 4] -> 9
 * x একবার নেওয়া মানে সব copy নেওয়া (x নিজে তাদের কখনো মোছে না), তাই
 * earn[x] = x * count(x)। x বাছলে x-1 আর x+1 নিষিদ্ধ: এটি মানের সারি 0, 1, 2, ..., max-এ
 * HOUSE ROBBER।
 * আলাদা মানের subset-এ brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long delete_and_earn(const int *a, int n)
{
    long long earn[10001] = {0};
    int mx = 0;
    for (int i = 0; i < n; i++) { earn[a[i]] += a[i]; if (a[i] > mx) mx = a[i]; }
    long long p2 = 0, p1 = 0;
    for (int v = 0; v <= mx; v++) { long long cur = p1 > p2 + earn[v] ? p1 : p2 + earn[v]; p2 = p1; p1 = cur; }
    return p1;
}

int main(void)
{
    int a[] = {3, 4, 2}, b[] = {2, 2, 3, 3, 3, 4};
    assert(delete_and_earn(a, 3) == 6 && delete_and_earn(b, 6) == 9);
    int x[40];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 30);
        for (int i = 0; i < n; i++) x[i] = rnd(1, 12);
        long long best = 0;
        for (int mask = 0; mask < (1 << 13); mask++) {   /* কোন আলাদা মান নেওয়া হলো */
            if (mask & (mask >> 1)) continue;
            long long s = 0;
            for (int i = 0; i < n; i++) if (mask >> x[i] & 1) s += x[i];
            if (s > best) best = s;
        }
        assert(delete_and_earn(x, n) == best);
    }
    printf("p08 OK\n");
    return 0;
}
