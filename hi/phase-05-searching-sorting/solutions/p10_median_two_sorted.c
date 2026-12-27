/* प्रश्न 10: O(log(min(n, m))) में दो sorted ऐरे का median।
 * Binary search करें कि बाएँ आधे के लिए छोटे ऐरे A से कितने तत्व (i) लें;
 * फिर j = half - i B से आते हैं। Split सही है जब
 *     A[i-1] <= B[j]  and  B[j-1] <= A[i]
 * (बाएँ का सब <= दाएँ का सब)। अनुपस्थित पड़ोसी
 * -infinity / +infinity माने जाते हैं।
 * Median = max(left) अगर कुल विषम है, वरना (max(left) + min(right)) / 2।
 */
#include <stdio.h>
#include <limits.h>
#include <math.h>
#include <assert.h>
#include "sort_check.h"

double median(const int *A, int n, const int *B, int m)
{
    if (n > m) return median(B, m, A, n);          /* छोटे वाले पर binary search */
    int half = (n + m + 1) / 2, lo = 0, hi = n;
    while (lo <= hi) {
        int i = lo + (hi - lo) / 2, j = half - i;
        int Al = i ? A[i - 1] : INT_MIN, Ar = i < n ? A[i] : INT_MAX;
        int Bl = j ? B[j - 1] : INT_MIN, Br = j < m ? B[j] : INT_MAX;
        if (Al > Br) hi = i - 1;                   /* A से बहुत ज़्यादा लिए */
        else if (Bl > Ar) lo = i + 1;              /* A से बहुत कम लिए */
        else {
            int left = Al > Bl ? Al : Bl;
            if ((n + m) % 2) return left;
            int right = Ar < Br ? Ar : Br;
            return ((double)left + right) / 2.0;
        }
    }
    return 0;                                      /* मान्य इनपुट के लिए कभी नहीं पहुँचते */
}

int main(void)
{
    int a[] = {1, 3}, b[] = {2};
    assert(median(a, 2, b, 1) == 2.0);
    int c[] = {1, 2}, d[] = {3, 4};
    assert(median(c, 2, d, 2) == 2.5);
    int x[60], y[60], z[120];
    for (int t = 0; t < 1000; t++) {
        int n = sc_rand(0, 60), m = sc_rand(0, 60);
        if (n + m == 0) continue;
        for (int i = 0; i < n; i++) z[i] = x[i] = sc_rand(-100, 100);
        for (int i = 0; i < m; i++) z[n + i] = y[i] = sc_rand(-100, 100);
        qsort(x, n, sizeof(int), sc_cmp); qsort(y, m, sizeof(int), sc_cmp); qsort(z, n + m, sizeof(int), sc_cmp);
        int L = n + m;
        double want = L % 2 ? z[L / 2] : (z[L / 2 - 1] + z[L / 2]) / 2.0;
        assert(fabs(median(x, n, y, m) - want) < 1e-9);
    }
    printf("p10 OK\n");
    return 0;
}
