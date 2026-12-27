/* Example 06: LONGEST INCREASING SUBSEQUENCE (sakhti se badhta, contiguous nahi).
 *   [10, 9, 2, 5, 3, 7, 101, 18] -> 4   (2, 3, 7, 18)
 * (a) O(n^2) DP: dp[i] = i par KHATAM hone wale LIS ki lambai
 *                dp[i] = 1 + max(dp[j]) jahan j < i aur a[j] < a[i]
 *     Jawab max(dp[i]) hai - dp[n-1] nahi! (LIS kahin bhi khatam ho sakta hai)
 * (b) O(n log n) "PATIENCE SORTING": tails[k] = lambai k+1 ke increasing subsequence ki
 *     sabse chhoti sambhav AAKHRI value. Har x ke liye, pehla tail jo >= x ho
 *     binary-search karo aur use badlo (ya jodo). len(tails) = jawab.
 *     tails khud LIS NAHI hai - ek dobara banane ke liye parent links rakho.
 * Asli zindagi: sudharte test scores ka sabse lamba silsila; boxes stack karna;
 * version histories mein "sabse lambi chain".
 * Dono subsets par brute force se jaanche gaye; dobara bana sequence verify kiya jaata hai.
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

int lis_nlogn(const int *a, int n, int *seq)           /* seq mein ek LIS bhi likhta hai */
{
    int tails_idx[3000], parent[3000], len = 0;        /* INDICES store karo taaki dobara bana sakein */
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = len;                          /* value >= a[i] wala pehla tail */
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
        for (int i = 1; i < k; i++) assert(s[i - 1] < s[i]);   /* badhta hua ... */
        for (int i = 0, j = 0; i < k; i++) { while (j < n && x[j] != s[i]) j++; assert(j < n); j++; }   /* ... aur ek subsequence */
    }
    for (int i = 0; i < 3000; i++) x[i] = rnd(0, 100000);   /* bada: dono tareeke sahmat hain */
    assert(lis_n2(x, 3000) == lis_nlogn(x, 3000, s));
    printf("LIS OK\n");
    return 0;
}
