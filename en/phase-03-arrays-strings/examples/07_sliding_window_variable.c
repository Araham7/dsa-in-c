/*
 * 07_sliding_window_variable.c
 * ----------------------------
 * Topic : Variable-size sliding window. The window [l, r] GROWS by moving r and
 *         SHRINKS by moving l, keeping some condition true.
 *
 * Template ("longest window that stays valid"):
 *   l = 0
 *   for r in 0..n-1:
 *       add a[r] to the window
 *       while window is INVALID: remove a[l], l++
 *       answer = max(answer, r - l + 1)
 *
 * Each index enters once (r) and leaves once (l) -> O(n) total, even with the
 * inner while loop.
 *
 * Works when "valid" is MONOTONE: if a window is valid, every smaller window
 * inside it is valid too (e.g. sums of NON-NEGATIVE numbers, distinct characters).
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

/* smallest length of a subarray with sum >= target (all a[i] > 0), 0 if none */
int min_len_sum_at_least(const int *a, int n, int target)
{
    int l = 0, best = n + 1;
    long long s = 0;
    for (int r = 0; r < n; r++) {
        s += a[r];
        while (s >= target) {                 /* valid: try to shrink */
            if (r - l + 1 < best) best = r - l + 1;
            s -= a[l++];
        }
    }
    return best == n + 1 ? 0 : best;
}

/* longest substring without repeating characters */
int longest_unique(const char *s)
{
    int count[256] = {0};
    int l = 0, best = 0;
    for (int r = 0; s[r]; r++) {
        unsigned char c = (unsigned char)s[r];
        count[c]++;
        while (count[c] > 1)                  /* invalid: duplicate c inside window */
            count[(unsigned char)s[l++]]--;
        if (r - l + 1 > best) best = r - l + 1;
    }
    return best;
}

int main(void)
{
    int a[] = {2, 3, 1, 2, 4, 3};
    printf("min length with sum >= 7: %d\n", min_len_sum_at_least(a, 6, 7));   /* [4,3] */
    assert(min_len_sum_at_least(a, 6, 7) == 2);
    assert(min_len_sum_at_least(a, 6, 100) == 0);

    const char *tests[] = {"abcabcbb", "bbbbb", "pwwkew", "", "dvdf"};
    int expect[] = {3, 1, 3, 0, 3};
    for (int i = 0; i < 5; i++) {
        printf("longest unique in \"%s\" = %d\n", tests[i], longest_unique(tests[i]));
        assert(longest_unique(tests[i]) == expect[i]);
    }
    return 0;
}
