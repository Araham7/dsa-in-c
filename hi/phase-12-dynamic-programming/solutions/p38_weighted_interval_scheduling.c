/* प्रश्न 38: Weighted interval scheduling ("job scheduling में अधिकतम profit")।
 *             Profits वाले jobs [start, end); अधिकतम कुल profit वाले
 *             non-overlapping jobs चुनें।
 * Phase 11 का greedy (सबसे जल्दी end) सिर्फ़ तब optimal है जब हर job की क़ीमत समान हो।
 * DP: jobs को END से sort करें। dp[i] = पहले i jobs इस्तेमाल करके best profit।
 *   dp[i] = max( dp[i-1],                         job i छोड़ें
 *                profit[i] + dp[p(i)] )           इसे लें; p(i) = उन jobs की संख्या जो
 *                                                 <= start[i] पर ख़त्म होती हैं  (binary search)
 * O(n log n)। चुने गए jobs भी दोबारा बनाएँ।
 * Subsets पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int s, e, p, id; } Job;
static int by_end(const void *a, const void *b) { return ((const Job *)a)->e - ((const Job *)b)->e; }

long long max_profit(Job *j, int n, int *chosen, int *nc)
{
    qsort(j, n, sizeof(Job), by_end);
    long long *dp = calloc(n + 1, sizeof(long long));
    int *prev = malloc((n + 1) * sizeof(int));
    for (int i = 1; i <= n; i++) {
        int lo = 0, hi = i - 1;                        /* पहले i-1 jobs में से कितने <= start पर ख़त्म होते हैं */
        while (lo < hi) { int mid = (lo + hi + 1) / 2; if (j[mid - 1].e <= j[i - 1].s) lo = mid; else hi = mid - 1; }
        prev[i] = lo;
        long long take = j[i - 1].p + dp[lo];
        dp[i] = dp[i - 1] > take ? dp[i - 1] : take;
    }
    *nc = 0;
    for (int i = n; i > 0; ) {                         /* दोबारा बनाएँ */
        if (dp[i] == dp[i - 1]) i--;
        else { chosen[(*nc)++] = j[i - 1].id; i = prev[i]; }
    }
    long long r = dp[n];
    free(dp); free(prev);
    return r;
}

int main(void)
{
    Job a[] = {{1, 3, 50, 0}, {2, 4, 10, 1}, {3, 5, 40, 2}, {3, 6, 70, 3}};
    int ch[64], nc;
    assert(max_profit(a, 4, ch, &nc) == 120);
    Job x[16], orig[16];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 13);
        for (int i = 0; i < n; i++) { x[i].s = rnd(0, 20); x[i].e = x[i].s + rnd(1, 8); x[i].p = rnd(1, 50); x[i].id = i; orig[i] = x[i]; }
        long long best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1; long long s = 0;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) {
                s += orig[i].p;
                for (int k = i + 1; k < n; k++) if ((mask >> k & 1) && orig[i].s < orig[k].e && orig[k].s < orig[i].e) { ok = 0; break; }
            }
            if (ok && s > best) best = s;
        }
        long long got = max_profit(x, n, ch, &nc);
        assert(got == best);
        long long s = 0;                               /* दोबारा बने jobs: compatible और 'best' के बराबर */
        for (int a1 = 0; a1 < nc; a1++) {
            s += orig[ch[a1]].p;
            for (int b1 = a1 + 1; b1 < nc; b1++) assert(orig[ch[a1]].e <= orig[ch[b1]].s || orig[ch[b1]].e <= orig[ch[a1]].s);
        }
        assert(s == best);
    }
    printf("p38 OK\n");
    return 0;
}
