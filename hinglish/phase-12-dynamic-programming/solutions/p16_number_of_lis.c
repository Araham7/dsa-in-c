/* Problem 16: Longest increasing subsequences ki SANKHYA (sakhti se badhte).
 *   [1, 3, 5, 4, 7] -> 2  (1 3 5 7 aur 1 3 4 7);   [2, 2, 2, 2, 2] -> 5
 * Do arrays: len[i] = i par khatam LIS lambai, cnt[i] = us lambai ke kitne LIS i par khatam.
 *   j < i ke liye jahan a[j] < a[i]:
 *     len[j] + 1 > len[i]  -> len[i] = len[j] + 1, cnt[i] = cnt[j]   (naya best: reset)
 *     len[j] + 1 == len[i] -> cnt[i] += cnt[j]                       (ek aur tareeka)
 * Jawab = len[i] == max lambai wale i par cnt[i] ka sum.  O(n^2).
 * Subsets (index sets ki tarah) par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long count_lis(const int *a, int n)
{
    int len[2000], best = 0;
    long long cnt[2000], total = 0;
    for (int i = 0; i < n; i++) {
        len[i] = 1; cnt[i] = 1;
        for (int j = 0; j < i; j++) if (a[j] < a[i]) {
            if (len[j] + 1 > len[i]) { len[i] = len[j] + 1; cnt[i] = cnt[j]; }
            else if (len[j] + 1 == len[i]) cnt[i] += cnt[j];
        }
        if (len[i] > best) { best = len[i]; total = cnt[i]; }
        else if (len[i] == best) total += cnt[i];
    }
    return total;
}

int main(void)
{
    int a[] = {1, 3, 5, 4, 7}, b[] = {2, 2, 2, 2, 2};
    assert(count_lis(a, 5) == 2 && count_lis(b, 5) == 5);
    int x[16];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 14);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 6);
        int best = 0; long long ways = 0;
        for (int mask = 1; mask < (1 << n); mask++) {
            int last = -1, ok = 1;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { if (x[i] <= last) ok = 0; last = x[i]; }
            if (!ok) continue;
            int c = __builtin_popcount(mask);
            if (c > best) { best = c; ways = 1; } else if (c == best) ways++;
        }
        assert(count_lis(x, n) == ways);
    }
    printf("p16 OK\n");
    return 0;
}
