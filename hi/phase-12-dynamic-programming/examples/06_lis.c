/* उदाहरण 06: LONGEST INCREASING SUBSEQUENCE (सख़्ती से बढ़ता, contiguous नहीं)।
 *   [10, 9, 2, 5, 3, 7, 101, 18] -> 4   (2, 3, 7, 18)
 * (a) O(n^2) DP: dp[i] = i पर ख़त्म होने वाले LIS की लंबाई
 *                dp[i] = 1 + max(dp[j]) जहाँ j < i और a[j] < a[i]
 *     उत्तर max(dp[i]) है - dp[n-1] नहीं! (LIS कहीं भी ख़त्म हो सकता है)
 * (b) O(n log n) "PATIENCE SORTING": tails[k] = लंबाई k+1 के increasing subsequence का
 *     सबसे छोटा संभव आख़िरी मान। हर x के लिए, पहला tail जो >= x हो
 *     binary-search करें और उसे बदलें (या जोड़ें)। len(tails) = उत्तर।
 *     tails ख़ुद LIS नहीं है - एक दोबारा बनाने के लिए parent links रखें।
 * असल ज़िंदगी: सुधरते test scores का सबसे लंबा सिलसिला; boxes stack करना;
 * version histories में "सबसे लंबी chain"।
 * दोनों subsets पर brute force से जाँचे गए; दोबारा बना sequence verify किया जाता है।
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

int lis_nlogn(const int *a, int n, int *seq)           /* seq में एक LIS भी लिखता है */
{
    int tails_idx[3000], parent[3000], len = 0;        /* INDICES store करें ताकि दोबारा बना सकें */
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = len;                          /* मान >= a[i] वाला पहला tail */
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
        for (int i = 1; i < k; i++) assert(s[i - 1] < s[i]);   /* बढ़ता हुआ ... */
        for (int i = 0, j = 0; i < k; i++) { while (j < n && x[j] != s[i]) j++; assert(j < n); j++; }   /* ... और एक subsequence */
    }
    for (int i = 0; i < 3000; i++) x[i] = rnd(0, 100000);   /* बड़ा: दोनों तरीके सहमत हैं */
    assert(lis_n2(x, 3000) == lis_nlogn(x, 3000, s));
    printf("LIS OK\n");
    return 0;
}
