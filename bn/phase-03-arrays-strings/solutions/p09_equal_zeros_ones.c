/* সমস্যা 09: সমান 0 আর 1-ওয়ালা দীর্ঘতম সংলগ্ন subarray।
 *   [0,1,0,0,1,1,0] -> 6  ([1,0,0,1,1,0] বা [0,1,0,0,1,1])
 * পদ্ধতি: 0-কে -1 ধরো। সমান গণনা <=> subarray যোগফল 0 <=> দুটি সমান prefix sum।
 *   Prefix sum সবসময় [-n, n]-এ, তাই hash map-এর বদলে অ্যারে ব্যবহার করো
 *   first[sum + n] = প্রথম index যেখানে সেই prefix sum দেখা গেছে।
 *   দৈর্ঘ্য = i - first[sum]। O(n) সময়, O(n) জায়গা।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

int longest_balanced(const int *a, int n)
{
    int *first = malloc((2 * n + 1) * sizeof *first);
    if (!first) return -1;
    for (int i = 0; i <= 2 * n; i++) first[i] = -2;     /* -2 = দেখা হয়নি */
    first[n] = -1;                                       /* prefix sum 0 "index -1-এ" */
    int sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        sum += a[i] ? 1 : -1;
        if (first[sum + n] == -2) first[sum + n] = i;    /* সবচেয়ে আগেরটা রাখো */
        else if (i - first[sum + n] > best) best = i - first[sum + n];
    }
    free(first);
    return best;
}

int main(void)
{
    int a[] = {0, 1, 0, 0, 1, 1, 0};
    assert(longest_balanced(a, 7) == 6);
    int r[200];
    for (int t = 0; t < 400; t++) {
        int n = rnd_range(1, 200), best = 0;
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 1);
        for (int l = 0; l < n; l++) { int s = 0; for (int k = l; k < n; k++) { s += r[k] ? 1 : -1; if (!s && k - l + 1 > best) best = k - l + 1; } }
        assert(longest_balanced(r, n) == best);
    }
    printf("p09 OK\n");
    return 0;
}
