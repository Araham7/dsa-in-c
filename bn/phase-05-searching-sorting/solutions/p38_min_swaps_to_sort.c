/* সমস্যা 38: ভিন্ন মানের অ্যারে sort করতে ন্যূনতম অদলবদল (যেকোনো দুটি
 *             অবস্থান)।   [4,3,2,1] -> 2,   [1,5,4,3,2] -> 2
 * প্রতিটি উপাদানের একটি target index আছে (sort-এর পর তার অবস্থান)। এটি একটি
 * বিন্যাস গড়ে, যা CYCLE-এ ভাঙে। দৈর্ঘ্য L-এর cycle-এ ঠিক
 * L - 1টি অদলবদল লাগে।  উত্তর = cycle-এর ওপর (L - 1)-এর যোগফল = n - (cycle-এর সংখ্যা)।
 * ছোট n-এ সব বিন্যাসে BFS দিয়ে যাচাই (আসল ন্যূনতম)।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

typedef struct { int val, idx; } VI;
static int by_val(const void *x, const void *y) { return sc_cmp(&((const VI *)x)->val, &((const VI *)y)->val); }

int min_swaps(const int *a, int n)
{
    VI *v = malloc((n + 1) * sizeof *v);
    char *seen = calloc(n + 1, 1);
    if (!v || !seen) { free(v); free(seen); return -1; }
    for (int i = 0; i < n; i++) v[i] = (VI){a[i], i};
    qsort(v, n, sizeof *v, by_val);                /* v[k].idx = k-তম ক্ষুদ্রতম এখন কোথায় */
    int swaps = 0;
    for (int k = 0; k < n; k++) {
        if (seen[k] || v[k].idx == k) continue;
        int len = 0, j = k;
        while (!seen[j]) { seen[j] = 1; j = v[j].idx; len++; }   /* cycle ধরে চলো */
        swaps += len - 1;
    }
    free(v); free(seen);
    return swaps;
}

/* 0..n-1-এর বিন্যাসে BFS (n <= 6): আসল ন্যূনতম অদলবদল গণনা */
static int encode(const int *p, int n) { int c = 0; for (int i = 0; i < n; i++) c = c * 6 + p[i]; return c; }
int bfs_min(const int *start, int n)
{
    static int dist[46656], queue[46656][6];
    for (int i = 0; i < 46656; i++) dist[i] = -1;
    int head = 0, tail = 0;
    memcpy(queue[tail++], start, n * sizeof(int));
    dist[encode(start, n)] = 0;
    while (head < tail) {
        int *p = queue[head++], d = dist[encode(p, n)], sorted = 1;
        for (int i = 0; i < n; i++) if (p[i] != i) sorted = 0;
        if (sorted) return d;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            int q[6];
            memcpy(q, p, n * sizeof(int));
            int t = q[i]; q[i] = q[j]; q[j] = t;
            int e = encode(q, n);
            if (dist[e] < 0) { dist[e] = d + 1; memcpy(queue[tail++], q, n * sizeof(int)); }
        }
    }
    return -1;
}

int main(void)
{
    int a[] = {4, 3, 2, 1}, b[] = {1, 5, 4, 3, 2};
    assert(min_swaps(a, 4) == 2 && min_swaps(b, 5) == 2);
    for (int t = 0; t < 60; t++) {
        int n = sc_rand(1, 6), p[6];
        for (int i = 0; i < n; i++) p[i] = i;
        for (int i = n - 1; i > 0; i--) { int j = sc_rand(0, i); int x = p[i]; p[i] = p[j]; p[j] = x; }
        assert(min_swaps(p, n) == bfs_min(p, n));
    }
    printf("p38 OK\n");
    return 0;
}
