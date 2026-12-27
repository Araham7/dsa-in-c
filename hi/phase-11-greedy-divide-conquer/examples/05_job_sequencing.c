/* उदाहरण 05: Deadlines के साथ JOB SEQUENCING। हर job 1 time unit लेता है, उसकी
 *             deadline d और profit p है। Profit maximise करने के लिए jobs चुनें और schedule करें।
 * Greedy: jobs घटते profit में लें; हर एक को अपनी deadline से <= आख़िरी ख़ाली slot में रखें
 * (tight deadlines वाले jobs के लिए पहले के slots ख़ाली रखता है)। कोई slot न हो तो छोड़ें।
 * "d से <= आख़िरी ख़ाली slot" naive तरीके से खोजना O(n) है -> कुल O(n^2)।
 * UNION-FIND के साथ: parent[t] t से <= आख़िरी ख़ाली slot की ओर point करता है; slot t इस्तेमाल करना
 * उसे t-1 से जोड़ता है। कुल ~O(n log n) (sort)।
 * असल ज़िंदगी: freelancer चुनता है due dates से पहले कौन से paid tasks स्वीकार करे।
 * Subsets पर brute force से जाँचा (subset feasible है अगर और सिर्फ़ अगर, deadline से
 * sorted, i-वें job की deadline >= i हो)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int d, p; } Job;
static int by_profit(const void *a, const void *b) { return ((const Job *)b)->p - ((const Job *)a)->p; }

static int par[1000];
static int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }

long long job_sequencing(Job *j, int n, int *taken)
{
    qsort(j, n, sizeof(Job), by_profit);
    int maxd = 0;
    for (int i = 0; i < n; i++) if (j[i].d > maxd) maxd = j[i].d;
    for (int t = 0; t <= maxd; t++) par[t] = t;        /* slot t ख़ाली; slot 0 = "कोई slot नहीं" */
    long long profit = 0;
    *taken = 0;
    for (int i = 0; i < n; i++) {
        int slot = find(j[i].d);
        if (slot == 0) continue;                       /* उसकी deadline तक का हर slot इस्तेमाल हो चुका */
        par[slot] = slot - 1;                          /* इस्तेमाल करें: अगला search slot-1 पर गिरता है */
        profit += j[i].p;
        (*taken)++;
    }
    return profit;
}

int main(void)
{
    Job a[] = {{2, 100}, {1, 19}, {2, 27}, {1, 25}, {3, 15}};
    int k;
    assert(job_sequencing(a, 5, &k) == 142 && k == 3);  /* 100 + 27 + 15 */
    Job x[14], y[14];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 12);
        for (int i = 0; i < n; i++) { x[i].d = rnd(1, 6); x[i].p = rnd(1, 50); }
        long long best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int cnt[8] = {0}, ok = 1, used = 0;
            long long pr = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) { cnt[x[i].d]++; pr += x[i].p; }
            for (int d = 1; d <= 6; d++) { used += cnt[d]; if (used > d) ok = 0; }   /* <= d jobs समय d तक due */
            if (ok && pr > best) best = pr;
        }
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(job_sequencing(y, n, &k) == best);
    }
    printf("job sequencing OK\n");
    return 0;
}
