/* উদাহরণ 06: LONGEST INCREASING SUBSEQUENCE (কঠোরভাবে ঊর্ধ্বমুখী, contiguous নয়)।
 *   [10, 9, 2, 5, 3, 7, 101, 18] -> 4   (2, 3, 7, 18)
 * (a) O(n^2) DP: dp[i] = i-তে শেষ হওয়া LIS-এর দৈর্ঘ্য
 *                dp[i] = 1 + max(dp[j]) যেখানে j < i আর a[j] < a[i]
 *     উত্তর max(dp[i]) - dp[n-1] নয়! (LIS যেকোনো জায়গায় শেষ হতে পারে)
 * (b) O(n log n) "PATIENCE SORTING": tails[k] = k+1 দৈর্ঘ্যের increasing subsequence-এর
 *     ক্ষুদ্রতম সম্ভাব্য শেষ মান। প্রতিটি x-এর জন্য প্রথম tail যা >= x
 *     binary-search করো আর বদলাও (বা যোগ করো)। len(tails) = উত্তর।
 *     tails নিজে LIS নয় - একটি পুনর্গঠনে parent link রাখো।
 * বাস্তব জীবন: উন্নতিশীল test score-এর দীর্ঘতম ধারা; box stack করা;
 * version history-তে "দীর্ঘতম chain"।
 * দুটোই subset-এ brute force দিয়ে যাচাই; পুনর্গঠিত sequence যাচাই করা হয়।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int lis_n2(const int *a, int n)
{
    int dp[3000], best = 0;
    for (int i = 0; i < n; i++) {
        dp[i] = 1;
        for (int j = 0; j < i; j++) if (a[j] < a[i] && dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
        if (dp[i] > best) best = dp[i];
    }
    return best;
}

int lis_nlogn(const int *a, int n, int *seq)           /* seq-এ একটি LIS-ও লেখে */
{
    int tails_idx[3000], parent[3000], len = 0;        /* INDEX store করো যাতে পুনর্গঠন করা যায় */
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = len;                          /* মান >= a[i] এমন প্রথম tail */
        while (lo < hi) { int mid = (lo + hi) / 2; if (a[tails_idx[mid]] < a[i]) lo = mid + 1; else hi = mid; }
        parent[i] = lo ? tails_idx[lo - 1] : -1;
        tails_idx[lo] = i;
        if (lo == len) len++;
    }
    for (int k = len - 1, i = len ? tails_idx[len - 1] : -1; k >= 0; k--, i = parent[i]) seq[k] = a[i];
    return len;
}

int main(void)
{
    int a[] = {10, 9, 2, 5, 3, 7, 101, 18}, s[3000];
    assert(lis_n2(a, 8) == 4 && lis_nlogn(a, 8, s) == 4);
    int x[3000];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 14);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 10);
        int best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int last = -1, ok = 1, cnt = 0;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { if (x[i] <= last) ok = 0; last = x[i]; cnt++; }
            if (ok && cnt > best) best = cnt;
        }
        int k = lis_nlogn(x, n, s);
        assert(lis_n2(x, n) == best && k == best);
        for (int i = 1; i < k; i++) assert(s[i - 1] < s[i]);   /* ঊর্ধ্বমুখী ... */
        for (int i = 0, j = 0; i < k; i++) { while (j < n && x[j] != s[i]) j++; assert(j < n); j++; }   /* ... আর একটি subsequence */
    }
    for (int i = 0; i < 3000; i++) x[i] = rnd(0, 100000);   /* বড়: দুটি পদ্ধতি একমত */
    assert(lis_n2(x, 3000) == lis_nlogn(x, 3000, s));
    printf("LIS OK\n");
    return 0;
}
