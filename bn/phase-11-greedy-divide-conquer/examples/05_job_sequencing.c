/* উদাহরণ 05: Deadline-সহ JOB SEQUENCING। প্রতিটি job 1 time unit নেয়, তার
 *             deadline d আর profit p। Profit maximise করতে job বাছো আর schedule করো।
 * Greedy: job অবরোহী profit-এ নাও; প্রত্যেককে তার deadline-এর <= শেষ ফাঁকা slot-এ রাখো
 * (কড়া deadline-এর job-এর জন্য আগের slot খালি রাখে)। slot না থাকলে বাদ দাও।
 * "d-এর <= শেষ ফাঁকা slot" naive উপায়ে খোঁজা O(n) -> মোট O(n^2)।
 * UNION-FIND দিয়ে: parent[t] t-এর <= শেষ ফাঁকা slot-এর দিকে নির্দেশ করে; slot t ব্যবহার করলে
 * তা t-1-এ যুক্ত হয়। মোট ~O(n log n) (sort)।
 * বাস্তব জীবন: freelancer বাছে due date-এর আগে কোন paid task নেবে।
 * Subset-এ brute force দিয়ে যাচাই (subset সম্ভব যদি এবং কেবল যদি deadline অনুযায়ী
 * sorted, i-তম job-এর deadline >= i)।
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
    for (int t = 0; t <= maxd; t++) par[t] = t;        /* slot t ফাঁকা; slot 0 = "কোনো slot নেই" */
    long long profit = 0;
    *taken = 0;
    for (int i = 0; i < n; i++) {
        int slot = find(j[i].d);
        if (slot == 0) continue;                       /* তার deadline পর্যন্ত প্রতিটি slot ব্যবহৃত */
        par[slot] = slot - 1;                          /* ব্যবহার করো: পরের search slot-1-এ পড়ে */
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
            for (int d = 1; d <= 6; d++) { used += cnt[d]; if (used > d) ok = 0; }   /* <= d-টি job সময় d-এর মধ্যে due */
            if (ok && pr > best) best = pr;
        }
        for (int i = 0; i < n; i++) y[i] = x[i];
        assert(job_sequencing(y, n, &k) == best);
    }
    printf("job sequencing OK\n");
    return 0;
}
