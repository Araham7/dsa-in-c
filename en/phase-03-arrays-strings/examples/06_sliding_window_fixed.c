/*
 * 06_sliding_window_fixed.c
 * -------------------------
 * Topic : Fixed-size sliding window: process every window of k consecutive
 *         elements in O(n) total instead of O(n*k).
 *
 *   a = [2 1 5 1 3 2], k = 3
 *   window [2 1 5] sum 8
 *   slide: add a[3]=1, remove a[0]=2 -> [1 5 1] sum 7
 *   slide: add 3, remove 1          -> [5 1 3] sum 9   <- max
 *   slide: add 2, remove 5          -> [1 3 2] sum 6
 *
 * Template:
 *   build the first window (indices 0..k-1)
 *   for i = k .. n-1:  add a[i], remove a[i-k], record answer
 */

#include <stdio.h>
#include <assert.h>

long long max_window_sum(const int *a, int n, int k)
{
    long long s = 0;
    for (int i = 0; i < k; i++) s += a[i];
    long long best = s;
    for (int i = k; i < n; i++) {
        s += a[i] - a[i - k];            /* enter right, leave left */
        if (s > best) best = s;
    }
    return best;
}

/* count windows of size k with at most 'limit' vowels (uses a running count) */
int count_windows_vowels(const char *s, int n, int k, int limit)
{
    int v = 0, good = 0;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        v += (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
        if (i >= k) {
            char out = s[i - k];
            v -= (out == 'a' || out == 'e' || out == 'i' || out == 'o' || out == 'u');
        }
        if (i >= k - 1 && v <= limit) good++;
    }
    return good;
}

int main(void)
{
    int a[] = {2, 1, 5, 1, 3, 2};
    printf("max sum of 3 consecutive = %lld\n", max_window_sum(a, 6, 3));
    assert(max_window_sum(a, 6, 3) == 9);

    /* brute force comparison */
    int b[] = {4, -2, 7, 1, -9, 3, 3, 8, -1};
    for (int k = 1; k <= 9; k++) {
        long long best = -1000000;
        for (int i = 0; i + k <= 9; i++) {
            long long s = 0;
            for (int j = i; j < i + k; j++) s += b[j];
            if (s > best) best = s;
        }
        assert(best == max_window_sum(b, 9, k));
    }

    const char *s = "abciiidef";
    printf("windows of 3 with <= 1 vowel in \"%s\": %d\n", s, count_windows_vowels(s, 9, 3, 1));
    return 0;
}
