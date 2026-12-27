/* प्रश्न 14: Course schedule III। Course i d[i] दिन लेता है और day last[i] तक
 *             ख़त्म होना चाहिए। Courses एक-एक करके चलते हैं, day 1 से शुरू।
 *             आप अधिकतम कितने courses ले सकते हैं?
 * Regret heap के साथ greedy:
 *   - courses को deadline से process करें (EDF क्रम)
 *   - हर एक लें (time += d, d को MAX-heap में डालें)
 *   - अगर अब time > deadline, अब तक लिया सबसे लंबा course छोड़ें
 *     (सबसे लंबा छोड़ने से सबसे ज़्यादा समय बचता है; गिनती इस course से पहले जितनी
 *      ही रहती है, पर कम समय लगा - कभी बुरा नहीं)।
 * Subsets पर brute force से जाँचा (एक subset feasible है अगर, deadline
 * क्रम में, हर prefix समय पर ख़त्म हो)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { int d, last; } C;
static int by_last(const void *a, const void *b) { return ((const C *)a)->last - ((const C *)b)->last; }

int schedule_courses(C *c, int n)
{
    qsort(c, n, sizeof(C), by_last);
    Heap h = {0};
    long long time = 0;
    for (int i = 0; i < n; i++) {
        time += c[i].d;
        heap_push(&h, -(long long)c[i].d);
        if (time > c[i].last) time -= -heap_pop(&h);   /* अब तक का सबसे लंबा छोड़ें */
    }
    int r = h.n;
    heap_free(&h);
    return r;
}

int main(void)
{
    C a[] = {{100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200}};
    assert(schedule_courses(a, 4) == 3);
    C x[14], y[14];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 12);
        for (int i = 0; i < n; i++) { x[i].d = rnd(1, 10); x[i].last = rnd(1, 30); }
        for (int i = 0; i < n; i++) y[i] = x[i];
        qsort(x, n, sizeof(C), by_last);
        int best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            long long t = 0; int ok = 1;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { t += x[i].d; if (t > x[i].last) ok = 0; }
            if (ok && __builtin_popcount(mask) > best) best = __builtin_popcount(mask);
        }
        assert(schedule_courses(y, n) == best);
    }
    printf("p14 OK\n");
    return 0;
}
