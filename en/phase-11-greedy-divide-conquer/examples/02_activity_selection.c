/* Example 02: ACTIVITY SELECTION - the textbook greedy.
 *
 * n activities with [start, end). Pick the MAXIMUM number that don't overlap.
 * Greedy: sort by END time; take an activity if it starts at or after the end of
 * the last one taken.
 * Why it is right (exchange argument): the activity that ends first leaves the
 * most room for the rest. Any optimal answer can SWAP its first activity for the
 * earliest-ending one without losing anything.
 * Wrong greedy rules (try them!): earliest START, SHORTEST duration, fewest overlaps.
 * Real life: booking the maximum number of talks into one seminar hall.
 * Checked against brute force over all subsets.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int s, e; } Act;
static int by_end(const void *a, const void *b) { return ((const Act *)a)->e - ((const Act *)b)->e; }
static int by_start(const void *a, const void *b) { return ((const Act *)a)->s - ((const Act *)b)->s; }
static int by_len(const void *a, const void *b) { const Act *x = a, *y = b; return (x->e - x->s) - (y->e - y->s); }

/* the real algorithm: sort by end, one pass */
static int select_by_end(Act *a, int n)
{
    qsort(a, n, sizeof(Act), by_end);
    int count = 0, last_end = -1;
    for (int i = 0; i < n; i++) if (a[i].s >= last_end) { count++; last_end = a[i].e; }
    return count;
}

/* a GENERAL greedy for comparison: look at activities in the given order, take one
 * if it overlaps nothing taken so far. Only the "by end" order is guaranteed optimal. */
static int greedy(Act *a, int n, int (*cmp)(const void *, const void *))
{
    qsort(a, n, sizeof(Act), cmp);
    Act taken[16];
    int k = 0;
    for (int i = 0; i < n; i++) {
        int ok = 1;
        for (int j = 0; j < k; j++) if (a[i].s < taken[j].e && taken[j].s < a[i].e) { ok = 0; break; }
        if (ok) taken[k++] = a[i];
    }
    return k;
}

static int brute(const Act *a, int n)
{
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int ok = 1, cnt = 0;
        for (int i = 0; i < n && ok; i++) if (mask >> i & 1) {
            cnt++;
            for (int j = i + 1; j < n; j++) if ((mask >> j & 1) && a[i].s < a[j].e && a[j].s < a[i].e) { ok = 0; break; }
        }
        if (ok && cnt > best) best = cnt;
    }
    return best;
}

int main(void)
{
    Act talks[] = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}};
    printf("max talks in one hall: %d\n", select_by_end(talks, 11));
    assert(select_by_end(talks, 11) == 4);

    Act a[14], b[14];
    int start_fails = 0, len_fails = 0;
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 13);
        for (int i = 0; i < n; i++) { a[i].s = rnd(0, 20); a[i].e = a[i].s + rnd(1, 8); }
        int want = brute(a, n);
        for (int i = 0; i < n; i++) b[i] = a[i];
        assert(select_by_end(b, n) == want);
        for (int i = 0; i < n; i++) b[i] = a[i];
        assert(greedy(b, n, by_end) == want);
        for (int i = 0; i < n; i++) b[i] = a[i];
        start_fails += greedy(b, n, by_start) != want;
        for (int i = 0; i < n; i++) b[i] = a[i];
        len_fails += greedy(b, n, by_len) != want;
    }
    printf("earliest-END greedy: always optimal. earliest-START wrong in %d cases, shortest-FIRST wrong in %d cases (of 2000)\n", start_fails, len_fails);
    return 0;
}
