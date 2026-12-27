/*
 * 05_binary_search_on_answer.c
 * ----------------------------
 * Topic : "Binary search on the ANSWER". We don't search an array; we search
 *         the range of possible answers, using a yes/no test that is MONOTONE.
 *
 * Problem: n packages with weights w[i] must be shipped IN ORDER within D days.
 * Each day the ship carries a contiguous group with total <= capacity.
 * Find the minimum capacity.
 *
 *   can_ship(cap) : greedily fill each day; count days needed; days <= D ?
 *   Monotone: if capacity c works, every capacity > c also works.
 *
 *   capacity:  ... 13 14 [15] 16 17 ...
 *   can_ship:  ... no no  YES YES YES ...   <- find the first YES
 *
 *   search range: lo = max(w) (must fit the heaviest), hi = sum(w) (1 day)
 * Cost: O(n log(sum)).
 */

#include <stdio.h>
#include <assert.h>

int can_ship(const int *w, int n, int days, long long cap)
{
    int used = 1;
    long long load = 0;
    for (int i = 0; i < n; i++) {
        if (load + w[i] > cap) { used++; load = 0; }   /* start a new day */
        load += w[i];
    }
    return used <= days;
}

long long min_capacity(const int *w, int n, int days)
{
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) { if (w[i] > lo) lo = w[i]; hi += w[i]; }
    while (lo < hi) {                                  /* find first cap with can_ship = yes */
        long long mid = lo + (hi - lo) / 2;
        if (can_ship(w, n, days, mid)) hi = mid;       /* works: maybe something smaller works */
        else lo = mid + 1;                             /* fails: need more */
    }
    return lo;
}

int main(void)
{
    int w[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    long long c = min_capacity(w, 10, 5);
    printf("minimum capacity for 5 days = %lld\n", c);
    assert(c == 15);
    /* brute check: try every capacity */
    for (int d = 1; d <= 10; d++) {
        long long best = -1;
        for (long long cap = 1; cap <= 55 && best < 0; cap++) {
            int ok = 1;
            for (int i = 0; i < 10; i++) if (w[i] > cap) ok = 0;
            if (ok && can_ship(w, 10, d, cap)) best = cap;
        }
        assert(min_capacity(w, 10, d) == best);
    }
    return 0;
}
