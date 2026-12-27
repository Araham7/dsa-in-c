/* Example 05: Deadlines ke saath JOB SEQUENCING. Har job 1 time unit leta hai, uski
 *             deadline d aur profit p hai. Profit maximise karne ke liye jobs chuno aur schedule karo.
 * Greedy: jobs GHATTE profit mein lo; har ek ko apni deadline se <= AAKHRI khaali slot mein rakho
 * (tight deadlines wale jobs ke liye pehle ke slots khaali rakhta hai). Koi slot na ho to chhodo.
 * "d se <= aakhri khaali slot" naive tareeke se dhoondhna O(n) hai -> kul O(n^2).
 * UNION-FIND ke saath: parent[t] t se <= aakhri khaali slot ki taraf point karta hai; slot t use karna
 * use t-1 se jodta hai. Kul ~O(n log n) (sort).
 * Asli zindagi: freelancer chunta hai due dates se pehle kaunse paid tasks sweekar kare.
 * Subsets par brute force se jaancha (subset feasible hai agar aur sirf agar, deadline se
 * sorted, i-th job ki deadline >= i ho).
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
    for (int t = 0; t <= maxd; t++) par[t] = t;        /* slot t khaali; slot 0 = "koi slot nahi" */
    long long profit = 0;
    *taken = 0;
    for (int i = 0; i < n; i++) {
        int slot = find(j[i].d);
        if (slot == 0) continue;                       /* uski deadline tak ka har slot use ho chuka */
        par[slot] = slot - 1;                          /* use karo: agla search slot-1 par girta hai */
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
            for (int d = 1; d <= 6; d++) { used += cnt[d]; if (used > d) ok = 0; }   /* <= d jobs time d tak due */
            if (ok && pr > best) best = pr;
        }
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(job_sequencing(y, n, &k) == best);
    }
    printf("job sequencing OK\n");
    return 0;
}
