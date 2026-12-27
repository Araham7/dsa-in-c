/* उदाहरण 07: EXCHANGE ARGUMENT से सिद्ध दो scheduling greedies।
 *
 * एक machine, n jobs, सब समय 0 पर उपलब्ध।
 *   (a) AVERAGE completion (waiting) time minimise करें -> SHORTEST job first (SPT)
 *       दो पास के jobs swap करना जहाँ लंबा पहले हो सिर्फ़ मदद ही कर सकता है।
 *   (b) jobs की deadlines हैं; MAXIMUM LATENESS (finish - deadline) minimise करें
 *       -> EARLIEST DEADLINE FIRST (EDF), job लंबाइयों की परवाह किए बिना।
 * Exchange argument, शब्दों में: कोई भी optimal क्रम लें; अगर दो पड़ोसी
 * "greedy क्रम से बाहर" हैं, उन्हें swap करें और दिखाएँ कि लागत बिगड़ती नहीं। दोहराएँ
 * जब तक क्रम greedy वाला न हो जाए -> greedy optimal है।
 * असल ज़िंदगी: photocopy दुकान 300-page thesis से पहले जल्दी वाले 2-page
 * jobs करती है; सबसे पास की due date से assignments जमा करना।
 * सभी permutations (n <= 7) से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int len, due; } J;
static int by_len(const void *a, const void *b) { return ((const J *)a)->len - ((const J *)b)->len; }
static int by_due(const void *a, const void *b) { return ((const J *)a)->due - ((const J *)b)->due; }

static long long total_completion(const J *j, int n) { long long t = 0, s = 0; for (int i = 0; i < n; i++) { t += j[i].len; s += t; } return s; }
static long long max_lateness(const J *j, int n) { long long t = 0, m = -(1LL << 60); for (int i = 0; i < n; i++) { t += j[i].len; if (t - j[i].due > m) m = t - j[i].due; } return m; }

static long long best_tc, best_ml;
static void perm(J *j, int k, int n)
{
    if (k == n) {
        long long a = total_completion(j, n), b = max_lateness(j, n);
        if (a < best_tc) best_tc = a;
        if (b < best_ml) best_ml = b;
        return;
    }
    for (int i = k; i < n; i++) { J t = j[k]; j[k] = j[i]; j[i] = t; perm(j, k + 1, n); t = j[k]; j[k] = j[i]; j[i] = t; }
}

int main(void)
{
    J x[8], y[8];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 7);
        for (int i = 0; i < n; i++) { x[i].len = rnd(1, 10); x[i].due = rnd(1, 30); }
        best_tc = best_ml = 1LL << 60;
        for (int i = 0; i < n; i++) y[i] = x[i];
        perm(y, 0, n);
        for (int i = 0; i < n; i++) y[i] = x[i];
        qsort(y, n, sizeof(J), by_len);
        assert(total_completion(y, n) == best_tc);
        for (int i = 0; i < n; i++) y[i] = x[i];
        qsort(y, n, sizeof(J), by_due);
        assert(max_lateness(y, n) == best_ml);
    }
    J shop[] = {{300, 0}, {2, 0}, {5, 0}, {1, 0}};
    printf("photocopy shop, thesis first: total wait %lld min; ", total_completion(shop, 4));
    qsort(shop, 4, sizeof(J), by_len);
    printf("shortest first: %lld min\n", total_completion(shop, 4));
    printf("SPT and EDF match brute force on all tests\n");
    return 0;
}
