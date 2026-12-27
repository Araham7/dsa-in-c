/* Example 05: JOB SEQUENCING with deadlines. Each job takes 1 time unit, has a
 *             deadline d and a profit p. Pick and schedule jobs to maximise profit.
 * Greedy: take jobs in DECREASING profit; put each in the LATEST free slot <= its
 * deadline (keeps earlier slots free for jobs with tight deadlines). Skip it if no slot.
 * Finding "the latest free slot <= d" naively is O(n) -> O(n^2) total.
 * With UNION-FIND: parent[t] points to the latest free slot <= t; using slot t
 * links it to t-1. Total ~O(n log n) (the sort).
 * Real life: a freelancer choosing which paid tasks to accept before their due dates.
 * Checked against brute force over subsets (a subset is feasible iff, sorted by
 * deadline, the i-th job has deadline >= i).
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
    for (int t = 0; t <= maxd; t++) par[t] = t;        /* slot t free; slot 0 = "no slot" */
    long long profit = 0;
    *taken = 0;
    for (int i = 0; i < n; i++) {
        int slot = find(j[i].d);
        if (slot == 0) continue;                       /* every slot up to its deadline is used */
        par[slot] = slot - 1;                          /* use it: next search falls through to slot-1 */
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
            for (int d = 1; d <= 6; d++) { used += cnt[d]; if (used > d) ok = 0; }   /* <= d jobs due by time d */
            if (ok && pr > best) best = pr;
        }
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(job_sequencing(y, n, &k) == best);
    }
    printf("job sequencing OK\n");
    return 0;
}
